#include <auroraapp.h>
#include <QQmlContext>
#include "PasswordManager.h"
#include <QtQuick>
#include <QStandardPaths>
#include <QDir>
#include "PasswordExpiryThread.h"
#include "sessionThread.h"
#include "LocationThread.h"
#include <QMutex>

int main(int argc, char *argv[])
{
    QScopedPointer<QGuiApplication> application(Aurora::Application::application(argc, argv));
    application->setOrganizationName(QStringLiteral("ru.pgu"));
    application->setApplicationName(QStringLiteral("lab7"));

    // Путь к каталогу данных приложения: /home/defaultuser/.local/share/ru.pgu/lab7/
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

    // Поток геопозиционирования запускается из QML после инициализации журнала.
    LocationThread *locationThread = new LocationThread();
    view->rootContext()->setContextProperty("locationThread", locationThread);


    view->setSource(Aurora::Application::pathTo(QStringLiteral("qml/lab7.qml")));
    view->show();

    int ret = application->exec();

    locationThread->stop();
    locationThread->wait();
    expiryThread->stop();
    expiryThread->wait();
    delete locationThread;
    delete expiryThread;
    delete sharedMutex;
    return ret;
}
