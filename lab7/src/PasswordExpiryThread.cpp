#include "PasswordExpiryThread.h"
#include "NotificationHelper.h"
#include <QDebug>
#include <QMutexLocker>

PasswordExpiryThread::PasswordExpiryThread(QMutex *mutex, QObject *parent)
    : QThread(parent), m_mutex(mutex)
{
}

PasswordExpiryThread::~PasswordExpiryThread()
{
    stop();
    wait();
}

void PasswordExpiryThread::stop()
{
    QMutexLocker locker(m_mutex);
    m_stop = true;
    m_cond.wakeAll();
}

qint64 PasswordExpiryThread::currentMSecs() const
{
    QMutexLocker locker(m_mutex);
    return QDateTime::currentMSecsSinceEpoch();
}

void PasswordExpiryThread::publishNotification(const QString &summary, const QString &body)
{
    QMutexLocker locker(m_mutex);
    NotificationHelper::publish(summary, body);
}

void PasswordExpiryThread::restart()
{
    stop();
    wait();
    {
        QMutexLocker locker(m_mutex);
        m_stop = false;
    }
    start();
    qDebug() << "Поток 2 Перезапущен";
}

void PasswordExpiryThread::run()
{
    qDebug() << "Запуск потока контроля срока действия пароля (поток 2)";

    // Временной параметр начала срока действия определяется после запуска потока
    qint64 passwordStart = QDateTime::currentMSecsSinceEpoch();
    bool warned = false;
    bool expired = false;

    while (true) {
        {
            QMutexLocker locker(m_mutex);
            if (m_stop) break;
        }

        qint64 elapsed = QDateTime::currentMSecsSinceEpoch() - passwordStart;

        if (!warned && elapsed >= T4 && elapsed < T3) {
            warned = true;
            qDebug() << "T4 достигнут: предупреждение";
            emit warningNotification(QStringLiteral("Срок действия пароля истекает"));
            QMutexLocker locker(m_mutex);
            NotificationHelper::publish(QStringLiteral("Пароль"), QStringLiteral("Срок действия пароля истекает"));
        }

        if (!expired && elapsed >= T3) {
            expired = true;
            qDebug() << "T3 достигнут: пароль истёк";
            emit expiredNotification(QStringLiteral("Срок действия пароля истек. Смените пароль"));
            QMutexLocker locker(m_mutex);
            NotificationHelper::publish(QStringLiteral("Пароль"), QStringLiteral("Срок действия пароля истек. Смените пароль"));
            emit passwordExpired();   // GUI покажет окно "Регистрация"
            break;
        }

        QThread::msleep(200);
    }

    qDebug() << "Завершение работы потока 2";
}
