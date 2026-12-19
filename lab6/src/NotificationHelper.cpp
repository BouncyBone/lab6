#include "NotificationHelper.h"
#include <QDBusInterface>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDebug>

void NotificationHelper::publish(const QString &summary, const QString &body)
{
    //Создание интерфейса к системному менеджеру уведомлений через D-Bus
    QDBusInterface iface(
        QStringLiteral("org.freedesktop.Notifications"), //Имя сервиса
        QStringLiteral("/org/freedesktop/Notifications"), //Путь к объекту
        QStringLiteral("org.freedesktop.Notifications"), //Интерфейс
        QDBusConnection::sessionBus()); //Шина

    if (!iface.isValid()) {
        qDebug() << "Не удалось создать DBus-интерфейс";
        return;
    }

    // Аргументы DBus-метода Notify:
    // app_name, replaces_id, app_icon, summary, body, actions,
    // hints, expire_timeout
    QVariantList args;
    args << QStringLiteral("ru.pgu.lab6")   // app_name
         << 0u                              // replaces_id, id уведобления для замены
         << QStringLiteral("icon-m-info")   // app_icon
         << summary                         // summary, заголовок
         << body                            // body, основной текст
         << QStringList()                   // actions, кнопки действий
         << QVariantMap()                   // hints, доп.параметры
         << -1;                             // expire_timeout, время до исчезновения

    // Отправляем запрос в D-Bus.
    // QDBus::NoBlock означает, что мы не ждем ответа,
    // чтобы не подвешивать поток, из которого вызвана эта функция.
    QDBusMessage reply = iface.callWithArgumentList(
        QDBus::NoBlock, QStringLiteral("Notify"), args);

    if (reply.type() == QDBusMessage::ErrorMessage) {
        qDebug() << "Ошибка:" << reply.errorMessage();
    }
    //Иначе уведомление опубликовано
}
