#include "PasswordManager.h"
#include <QDebug>
#include <QSqlQuery>
#include <QSqlError>
#include <QStandardPaths>
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <QDir>
#include <QCryptographicHash>
#include "sessionThread.h"
#include <QCoreApplication>
#include "NotificationHelper.h"
#include <QFileInfo>
#include <QUrl>

PasswordManager *PasswordManager::instance()
{
    static PasswordManager inst;
    return &inst;
}

//Конструктор PasswordManager, который инициализирует БД
PasswordManager::PasswordManager(QObject *parent) : QObject(parent)
{
    initAuthDatabase();
    qDebug() << "PasswordManager инициализирован";
}

//Деструктор
PasswordManager::~PasswordManager()
{
    if (m_authDb.isOpen()) {
        m_authDb.close();
    }
}

void PasswordManager::startSessionThread()
{
    if (m_sessionThread) return;
    if (!m_sharedMutex) m_sharedMutex = new QMutex();

    m_sessionThread = new SessionThread(m_sharedMutex, this);

    connect(m_sessionThread, &SessionThread::warningNotification,
            this, [](const QString &t){ qDebug() << t; });
    connect(m_sessionThread, &SessionThread::expiredNotification,
            this, [](const QString &t){ qDebug() << t; });
    connect(m_sessionThread, &SessionThread::sessionExpired,
            this, &PasswordManager::sessionExpiredSignal,
            Qt::QueuedConnection);
    connect(m_sessionThread, &QThread::finished, this, [this]() {m_sessionThread = nullptr;});

    m_sessionThread->start();
}

//Остановка потока 1
void PasswordManager::stopSessionThread()
{
    if (!m_sessionThread) return;
    m_sessionThread->stop();
    m_sessionThread->wait();
    delete m_sessionThread;
    m_sessionThread = nullptr;
    qDebug() << "Поток 1 остановлен";
}

//Обнуление счетчика неправильных паролей
void PasswordManager::resetFailedAttempts()
{
    if (m_failedAttempts != 0) {
        m_failedAttempts = 0;
        emit failedAttemptsChanged();
    }
}

void PasswordManager::showNotification(const QString &summary, const QString &body)
{
    NotificationHelper::publish(summary, body);
}

//Инициализация БД1
void PasswordManager::initAuthDatabase()
{
    //Определение пути к каталогу данных приложения
    QString dbPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir dir;
    if (!dir.exists(dbPath)) {
        dir.mkpath(dbPath);
    }

    // Устанавливаем путь к файлу БД
    QString dbFile = dbPath + "/auth.db";
    // Создаём подключение к SQLite с именем "authConnection"
    m_authDb = QSqlDatabase::addDatabase("QSQLITE", "authConnection");
    m_authDb.setDatabaseName(dbFile);

    if (!m_authDb.open()) {
        qDebug() << "Ошибка открытия БД1:" << m_authDb.lastError().text();
        return;
    }

    // Создаём таблицу t_auth, если она не существует
    QSqlQuery query(m_authDb);
    if (!query.exec("CREATE TABLE IF NOT EXISTS t_auth (pass TEXT)")) {
        qDebug() << "Ошибка создания таблицы:" << query.lastError().text();
        return;
    }
    ensurePhotoColumns();

    qDebug() << "БД1 успешно инициализирована";
}

bool PasswordManager::verifySha384()
{
    static const QByteArray control= QByteArrayLiteral("The quick brown fox jumps over the lazy dog");
    const QByteArray expected =
        "CA737F1014A48F4C0B6DD43CB177B0AF"
        "D9E5169367544C494011E3317DBF9A50"
        "9CB1E5DC1E85A941BBEE3D7F2AFBC9B1";

    QByteArray actualHex = QCryptographicHash::hash(control, QCryptographicHash::Sha384).toHex().toUpper();

    bool ok = (actualHex == expected);

    if (ok) {
        qDebug() << "[КОНТРОЛЬ] SHA-384 - OK";
    } else {
        qDebug() << "[КОНТРОЛЬ] SHA-384 - ОШИБКА";
        qDebug() << "  ожидалось:" << expected;
        qDebug() << "  получено :" << actualHex;
    }
    return ok;
}

// Соль: текущая дата/время в формате ДДММГГЧЧММСС
QString PasswordManager::saltNow()
{
    return QDateTime::currentDateTime().toString("ddMMyyHHmmss");
}

//Возвращает вычисленную соль
QString PasswordManager::currentSalt() const
{
    return saltNow();
}

// SHA-384 -> hex-строка
QString PasswordManager::sha384Hex(const QString &data)
{
    if (!verifySha384()) {
        qDebug() << "Ошибка контроля SHA-384 — вычисление прервано";
        return QString();   // пустая строка = признак ошибки
    }
    QByteArray hash = QCryptographicHash::hash(data.toUtf8(),QCryptographicHash::Sha384).toHex().toUpper();
    QString hex = QString::fromLatin1(hash);

    qDebug() << "[SHA-384] вход:" << data;
    qDebug() << "[SHA-384] хэш:" << hex;

    return hex;
}

// Генерирует пароль, считает эталонный хэш, пишет в БД1
QString PasswordManager::generateAndSavePassword(const QString &sourceData)
{
    if (sourceData.isEmpty()) {
        qDebug() << "generateAndSavePassword: исходные данные пусты";
        return QString();
    }

    QString salt = saltNow();

    qDebug() << "[SHA-384] исходные данные:" << sourceData;
    qDebug() << "[SHA-384] соль (ДДММГГЧЧММСС):" << salt;

    QString hash1 = sha384Hex(sourceData + salt);
    if (hash1.isEmpty()) {            // контроль не пройден
        emit controlError("SHA-384");
        return QString();
    }
    qDebug() << "SHA-384(данные+соль):" << hash1;
    QString generated = hash1.left(6);
    qDebug() << "Сформированный пароль:" << generated;

    // Эталонный хэш от сформированного пароля
    QString referenceHash = sha384Hex(generated);
    qDebug() << "Эталонный хэш (SHA-384):" << referenceHash;

    if (!savePasswordToDb(referenceHash)) {
        qDebug() << "Не удалось сохранить эталонный хэш";
        return QString();
    }

    m_password = generated;
    emit passwordChanged();

    return generated;
}

// Удаление предыдущего пароля и вставка нового
bool PasswordManager::savePasswordToDb(const QString &referenceHash)
{
    if (!m_authDb.isOpen()) {
        qDebug() << "БД1 не открыта";
        return false;
    }
    if (referenceHash.isEmpty()) {
        qDebug() << "Пустой эталонный хэш — запись отменена";
        return false;
    }

    QSqlQuery query(m_authDb);
    // Удаляем только предыдущую запись пароля, не затрагивая строки фотографий.
    if (!query.exec("DELETE FROM t_auth WHERE pass IS NOT NULL")) {
        qDebug() << "Ошибка удаления старого пароля:" << query.lastError().text();
        return false;
    }
    query.prepare("INSERT INTO t_auth (pass) VALUES (?)");
    query.addBindValue(referenceHash);

    if (!query.exec()) {
        qDebug() << "Ошибка сохранения пароля в БД1:" << query.lastError().text();
        return false;
    }

    qDebug() << "Пароль сохранен в БД1 (длина:" << referenceHash.length() << ")";
    return true;
}

void PasswordManager::clearPasswordInDb()  //Очистка данных о пароле в БД1
{
    if (!m_authDb.isOpen()) {
        qDebug() << "БД1 не открыта";
        return;
    }

    QSqlQuery query(m_authDb);
    if (!query.exec("DELETE FROM t_auth WHERE pass IS NOT NULL")) {
        qDebug() << "Ошибка очистки пароля в БД1:" << query.lastError().text();
        return;
    }

    qDebug() << "Пароль очищен в БД1";
}

QString PasswordManager::password() const //Геттер пароля
{
    return m_password;
}

//Установка нового пароля пользователя
void PasswordManager::setPassword(const QString &newPassword)
{
    if (newPassword.length() < 6) {
        qDebug() << "Пароль должен быть длиннее 6 символов";
        return;
    }

    qDebug() << "[SHA-384] ручной пароль:" << newPassword;

    // Считаем эталонный хэш от пароля
    QString referenceHash = sha384Hex(newPassword);
    if (referenceHash.isEmpty()) {
        emit controlError("SHA-384");
        return;
    }

    m_password = newPassword;
    if (!savePasswordToDb(referenceHash)) {
        qDebug() << "Не удалось сохранить эталонный хэш";
        return;
    }
    emit passwordChanged();
    qDebug() << "Пароль сохранён (эталонный хэш записан в БД1)";
}

//Функция проверки правильности пароля
void PasswordManager::checkPassword(const QString &enteredPassword)
{
    //Сначала загрузка пароля из БД
    if (!m_authDb.isOpen()) {
        qDebug() << "БД1 не открыта";
        return;
    }

    QSqlQuery query(m_authDb);
    // В t_auth также находятся строки фотографий (pass = NULL).
    // Берём только действительную запись пароля, иначе SQLite может вернуть
    // первой строку фотографии и аутентификация всегда завершится ошибкой.
    if (!query.exec("SELECT pass FROM t_auth "
                    "WHERE pass IS NOT NULL AND TRIM(pass) <> '' "
                    "ORDER BY rowid DESC LIMIT 1")) {
        qDebug() << "Ошибка загрузки хеша из БД1:" << query.lastError().text();
        return;
    }

    if (!query.next()) {
        qDebug() << "Эталонный хэш не найден в БД1";
        emit authenticationResult(false, m_failedAttempts);
        return;
    }

    //Проверка соответствия пароля
    QString storedHash = query.value(0).toString();
    qDebug() << "[SHA-384] проверка пароля, введённый пароль:" << enteredPassword;
    // Сравниваем хэш введённого пароля с эталоном из БД
    QString enteredHash = sha384Hex(enteredPassword);
    bool result = (storedHash == enteredHash);

    if (result) {
        resetFailedAttempts();            // сброс счётчика N
        emit authenticationResult(true, 0);
    } else {
        m_failedAttempts++;               // N++
        emit failedAttemptsChanged();
        qDebug() << "[Аутентификация] Неудачных подряд:" << m_failedAttempts;

        //блокировка на 10 секунд
        if (m_failedAttempts == C1)
            emit attemptsLimitReached(m_failedAttempts);

        //завершение работы приложения
        if (m_failedAttempts >= C2) {
            emit attemptsExceeded();
            QCoreApplication::exit(0);
        }

        emit authenticationResult(false, m_failedAttempts);
    }
}

//Функция сброса пароля
void PasswordManager::clearPassword()
{
    stopSessionThread();
    if (!m_password.isEmpty()) {
        m_password.clear();
        clearPasswordInDb();
        emit passwordChanged();
        emit passwordCleared();
        qDebug() << "Пароль сброшен";
    }
}

//Функция записи пароля в файл, которая возвращает результат
//true или false в зависимости от того, успешно ли завершение функции
bool PasswordManager::writeJournalToFile(const QString &content, const QString &fileName)
{
    qDebug() << "=== writeJournalToFile вызван ===";
    qDebug() << "Имя файла:" << fileName;
    qDebug() << "Содержимое:" << content;

    // Получаем путь к каталогу Documents
    QString docsPath = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    qDebug() << "Путь к Documents:" << docsPath;

    QDir dir;
    if (!dir.exists(docsPath)) {
        qDebug() << "Создаем каталог Documents";
        dir.mkpath(docsPath);
    }

    QString fullPath = docsPath + "/" + fileName;
    qDebug() << "Полный путь к файлу:" << fullPath;

    QFile file(fullPath);

    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream stream(&file);
        stream << content;
        file.close();
        qDebug() << "Файл успешно сохранен:" << fullPath;
        emit fileWriteCompleted(fileName, true);
        return true;
    } else {
        qDebug() << "ОШИБКА: Не удалось открыть файл для записи:" << fullPath;
        qDebug() << "Ошибка:" << file.errorString();
        emit fileWriteCompleted(fileName, false);
        return false;
    }
}

//Функция чтения текстового файла
//return содержимое файла в виде строки или пустую строку при ошибке
QString PasswordManager::readFileContent(const QString &filePath)
{
    QFile file(filePath);
    // Открываем файл для чтения в текстовом режиме
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream stream(&file);
        QString content = stream.readAll(); // Читаем всё содержимое
        file.close();
        qDebug() << "Файл успешно загружен:" << filePath;
        return content;
    } else {
        qDebug() << "Ошибка загрузки файла:" << filePath;
        return QString();
    }
}

//Возвращает путь к каталогу Documents
//Используется для формирования пути при записи/чтении файлов журнала
QString PasswordManager::getDocumentsPath()
{
    return QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
}

//Добавление столбцов под обработку фото
bool PasswordManager::ensurePhotoColumns()
{
    if (!m_authDb.isOpen())
        return false;

    QSqlQuery q(m_authDb);
    if (!q.exec("PRAGMA table_info(t_auth)")) {
        qDebug() << "Ошибка чтения структуры t_auth:" << q.lastError().text();
        return false;
    }

    QStringList cols;
    while (q.next())
        cols << q.value(1).toString();

    if (!cols.contains("filename")) {
        if (!q.exec("ALTER TABLE t_auth ADD COLUMN filename TEXT")) {
            qDebug() << "Ошибка добавления filename:" << q.lastError().text();
            return false;
        }
    }

    if (!cols.contains("hash")) {
        if (!q.exec("ALTER TABLE t_auth ADD COLUMN hash TEXT")) {
            qDebug() << "Ошибка добавления hash:" << q.lastError().text();
            return false;
        }
    }

    return true;
}

// Возвращает локальный путь независимо от того, передан обычный путь или file:// URL.
static QString normalizedLocalPath(const QString &input)
{
    if (input.isEmpty())
        return QString();

    const QUrl url(input);
    if (url.isLocalFile())
        return url.toLocalFile();

    if (input.startsWith("file:", Qt::CaseInsensitive))
        return QUrl::fromEncoded(input.toUtf8()).toLocalFile();

    return input;
}

// Создаёт отдельный каталог фотографий в Pictures приложения.
QString PasswordManager::photoDirectory()
{
    QString directory = QStandardPaths::writableLocation(QStandardPaths::PicturesLocation);
    if (directory.isEmpty())
        directory = QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/Photos";

    QDir dir;
    if (!dir.mkpath(directory)) {
        qDebug() << "Не удалось создать каталог фотографий:" << directory;
        return QString();
    }

    return directory;
}

//Вычисление SHA-384 хэша содержимого файла
QString PasswordManager::computeFileHash(const QString &filePath)
{
    const QString localPath = normalizedLocalPath(filePath);
    if (localPath.isEmpty())
        return QString();

    //Проверка алгоритма
    if (!verifySha384()) {
        emit controlError("SHA-384");
        return QString();
    }
    QFile file(localPath);
    if (!file.open(QIODevice::ReadOnly)) {
        qDebug() << "Не удалось открыть файл:" << filePath;
        return QString();
    }
    //Хеширование файла потоком
    QCryptographicHash hasher(QCryptographicHash::Sha384);
    if (!hasher.addData(&file)) {
        file.close();
        return QString();
    }
    file.close();
    return QString::fromLatin1(hasher.result().toHex().toUpper());
}

//Возврат только имени файла из всего пути
QString PasswordManager::fileNameFromPath(const QString &filePath)
{
    return QFileInfo(normalizedLocalPath(filePath)).fileName();
}

bool PasswordManager::savePhotoHash(const QString &filePath)
{
    if (!m_authDb.isOpen())
        return false;

    const QString localPath = normalizedLocalPath(filePath);
    if (localPath.isEmpty())
        return false;

    const QString hash = computeFileHash(localPath);
    const QString name = QFileInfo(localPath).fileName();

    if (hash.isEmpty() || name.isEmpty()) {
        emit photoHashSaved(name, false);
        showNotification("Ошибка", "Не удалось вычислить хэш фото");
        return false;
    }

    QSqlQuery query(m_authDb);
    query.prepare("INSERT OR REPLACE INTO t_auth (filename, hash) VALUES (?, ?)");
    query.addBindValue(name);
    query.addBindValue(hash);

    if (!query.exec()) {
        qDebug() << "Ошибка записи хэша фото:" << query.lastError().text();
        emit photoHashSaved(name, false);
        showNotification("Ошибка БД1", "Хэш не записан");
        return false;
    }

    emit photoHashSaved(name, true);
    showNotification("Фото сохранено", name + "\nХэш SHA-384 записан в БД1");
    return true;
}

// Поиск эталонного хеша по имени файла.
QString PasswordManager::findReferenceHash(const QString &fileName)
{
    if (!m_authDb.isOpen())
        return QString();

    QSqlQuery query(m_authDb);
    query.prepare("SELECT hash FROM t_auth WHERE filename = ? LIMIT 1");
    query.addBindValue(QFileInfo(normalizedLocalPath(fileName)).fileName());
    if (!query.exec()) {
        qDebug() << "Ошибка поиска хэша фотографии:" << query.lastError().text();
        return QString();
    }
    return query.next() ? query.value(0).toString() : QString();
}

// Сравнение фактического и эталонного хэшей.
bool PasswordManager::verifyPhotoHash(const QString &filePath)
{
    const QString localPath = normalizedLocalPath(filePath);
    const QString name = QFileInfo(localPath).fileName();
    const QString reference = findReferenceHash(name);

    if (localPath.isEmpty() || reference.isEmpty()) {
        emit photoVerifyResult(false, "Хэш для файла не найден в БД1");
        return false;
    }

    const QString actual = computeFileHash(localPath);
    bool ok = !actual.isEmpty() && (actual == reference);
    ok = false;
    emit photoVerifyResult(ok, ok ? "Хэш совпал — фото подлинное" : "Хэш не совпал — файл изменён");
    if (ok == false){
        showNotification("Ошибка открытия фото", "Хеш не совпал");
    }
    return ok;
}
