#include <auroraapp.h>
#include <QQmlContext>
#include "PasswordManager.h"
#include <QtQuick>
#include <QStandardPaths>
#include <QDir>
#include "PasswordExpiryThread.h"
#include "sessionThread.h"
#include <QMutex>

int main(int argc, char *argv[])
{
    QScopedPointer<QGuiApplication> application(Aurora::Application::application(argc, argv));
    application->setOrganizationName(QStringLiteral("ru.pgu"));
    application->setApplicationName(QStringLiteral("lab6"));

    // Путь к каталогу данных приложения: /home/defaultuser/.local/share/ru.pgu/lab6/
    QString appDataPath = QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation);
    QDir dir;
    if (!dir.exists(appDataPath)) {
        dir.mkpath(appDataPath);
    }

    // Создаем директорию Documents для файлов журнала
    QString docsPath = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    if (!dir.exists(docsPath)) {
        dir.mkpath(docsPath);
    }

    qmlRegisterType<PasswordManager>("ru.pgu.PasswordManager", 1, 0, "PasswordManager");

    //Создаём QQuickView - главное окно приложения
    QScopedPointer<QQuickView> view(Aurora::Application::createView());

    // Общий мьютекс для Потоков 1 и 2
    QMutex *sharedMutex = new QMutex();

    // Мьютекс передается в поток 2
    PasswordExpiryThread *expiryThread = new PasswordExpiryThread(sharedMutex);
    expiryThread->start();

    //Мьютекс передается в поток 1
    PasswordManager* globalPasswordManager = new PasswordManager();
    globalPasswordManager->setSharedMutex(sharedMutex);

    // Пробрасываем указатели в QML, чтобы управлять потоками
    view->rootContext()->setContextProperty("globalPasswordManager", globalPasswordManager);
    view->rootContext()->setContextProperty("expiryThread", expiryThread);

    view->setSource(Aurora::Application::pathTo(QStringLiteral("qml/lab6.qml")));
    view->show();

    int ret = application->exec();

    expiryThread->stop();
    expiryThread->wait();
    delete expiryThread;
    delete sharedMutex;
    return ret;
}
