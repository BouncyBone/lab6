#ifndef PASSWORDMANAGER_H
#define PASSWORDMANAGER_H

#include <QObject>
#include <QString>
#include <QSqlDatabase>
#include <QQmlEngine>
#include <QMutex>
class SessionThread;

class PasswordManager : public QObject
{
    Q_OBJECT
    //Свойство для доступа к паролю из QML (только чтение)
    Q_PROPERTY(QString password READ password NOTIFY passwordChanged)
    //Свойство, указывающее, установлен ли пароль
    Q_PROPERTY(bool hasPassword READ hasPassword NOTIFY passwordChanged)

public:
    //Захват мьютекса
    void setSharedMutex(QMutex *m) { m_sharedMutex = m; }
    //Конструктор и деструктор
    explicit PasswordManager(QObject *parent = nullptr);
    ~PasswordManager();

    //Геттеры
    static PasswordManager *instance();

    //Переменные
    QString password() const;
    bool hasPassword() const { return !m_password.isEmpty(); }

    //Управление потоком
    Q_INVOKABLE void startSessionThread();
    Q_INVOKABLE void stopSessionThread();

    // Ограничение неудачных попыток
    Q_PROPERTY(int failedAttempts READ failedAttempts NOTIFY failedAttemptsChanged)
    int failedAttempts() const { return m_failedAttempts; }
    Q_INVOKABLE void resetFailedAttempts();
    Q_INVOKABLE void showNotification(const QString &summary, const QString &body);

    //Методы, вызываемые из QML
    Q_INVOKABLE void setPassword(const QString &newPassword);
    Q_INVOKABLE void checkPassword(const QString &enteredPassword);
    Q_INVOKABLE void clearPassword();
    Q_INVOKABLE bool writeJournalToFile(const QString &content, const QString &fileName);
    Q_INVOKABLE QString readFileContent(const QString &filePath);
    Q_INVOKABLE QString getDocumentsPath();

    // Генерирует 6-символьный пароль, вычисляет хэш и сохраняет его в БД1.
    // Возвращает сформированный пароль (первые 6 символов SHA384).
    Q_INVOKABLE QString generateAndSavePassword(const QString &sourceData);
    Q_INVOKABLE QString currentSalt() const; // Возвращает соль (для отладки/отображения)

    //Работа с фото
    Q_INVOKABLE QString computeFileHash(const QString &filePath); //Вычисление хеша для файла
    Q_INVOKABLE bool savePhotoHash(const QString &filePath); //Запись хеша в БД
    Q_INVOKABLE QString photoDirectory(); // Каталог для сохранения фотографий
    Q_INVOKABLE QString findReferenceHash(const QString &fileName); //Поиск в БД хеша по имени
    Q_INVOKABLE bool verifyPhotoHash(const QString &filePath); //Сравнение хешей
    Q_INVOKABLE QString fileNameFromPath(const QString &filePath); //Обработка пути файла

signals: //Сигналы о выполнении функций для других файлов
    void failedAttemptsChanged();
    void attemptsLimitReached(int count);   // N == 3 -> блокировка на 10 с
    void attemptsExceeded();                // N == 9 -> завершение работы
    void sessionExpiredSignal();            // для возврата в окно "Аутентификация"
    void passwordChanged();
    void passwordCleared();
    void authenticationResult(bool success, int failedCount);
    void fileWriteCompleted(const QString &fileName, bool success);
    void fileContentLoaded(const QString &content);
    void controlError(const QString &algorithm); // Сигнал для вывода «Ошибка контроля» на экран
    void photoHashSaved(const QString &fileName, bool success); //Сохранение хеша в БД
    void photoVerifyResult(bool success, const QString &message); //Сравнение хешей

private: //Приватные переменные и методы
    QString m_password;
    QSqlDatabase m_authDb;

    SessionThread *m_sessionThread = nullptr;
    QMutex *m_sharedMutex = nullptr;
    int m_failedAttempts = 0;
    static constexpr int C1 = 3;
    static constexpr int C2 = 9;

    void initAuthDatabase();
    bool savePasswordToDb(const QString &password);
    void loadPasswordFromDb();
    void clearPasswordInDb();
    static QString saltNow();   // ДДММГГЧЧММСС
    static QString sha384Hex(const QString &data);  // SHA-384
    static bool verifySha384(); //Проверка на примерах
    bool ensurePhotoColumns(); //Создание столбцов под фото в БД
};

#endif // PASSWORDMANAGER_H
