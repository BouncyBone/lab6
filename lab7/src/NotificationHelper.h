#ifndef NOTIFICATIONHELPER_H
#define NOTIFICATIONHELPER_H

#include <QString>
#include <QVariantList>

// Публикация системных уведомлений средствами C++ через DBus
class NotificationHelper
{
public:
    static void publish(const QString &summary, const QString &body);
};

#endif // NOTIFICATIONHELPER_H
