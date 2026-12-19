#include "sessionThread.h"
#include "NotificationHelper.h"
#include <QDebug>
#include <QMutexLocker>

SessionThread::SessionThread(QMutex *mutex, QObject *parent): QThread(parent), m_mutex(mutex)
{
}

SessionThread::~SessionThread()
{
    stop();
    wait();
}

void SessionThread::stop()
{
    QMutexLocker locker(m_mutex);
    m_stop = true;
    m_cond.wakeAll();
}

// Чтение текущего времени — общий ресурс с Потоком 2 (под мьютексом)
qint64 SessionThread::currentMSecs() const
{
    QMutexLocker locker(m_mutex);
    return QDateTime::currentMSecsSinceEpoch();
}

// Публикация уведомления — общий ресурс с Потоком 2 (под мьютексом)
void SessionThread::publishNotification(const QString &summary, const QString &body)
{
    QMutexLocker locker(m_mutex);
    NotificationHelper::publish(summary, body);
}

void SessionThread::run()
{
    qDebug() << "Запущен поток 1";

    // Временной параметр начала сеанса определяется после запуска потока
    qint64 sessionStart = QDateTime::currentMSecsSinceEpoch();
    bool warned = false;
    bool expired = false;

    while (true) {
        {
            QMutexLocker locker(m_mutex);
            if (m_stop) break;
        }

        qint64 elapsed = currentMSecs() - sessionStart;

        if (!warned && elapsed >= T2 && elapsed < T1) {
            warned = true;
            qDebug() << "T2 достигнут: предупреждение";
            emit warningNotification(QStringLiteral("Срок действия сеанса истекает"));
            publishNotification(
                QStringLiteral("Сеанс"),
                QStringLiteral("Срок действия сеанса истекает"));
        }

        if (!expired && elapsed >= T1) {
            expired = true;
            qDebug() << "T1 достигнут: сеанс истёк";
            emit expiredNotification(
                QStringLiteral("Срок действия сеанса истек"));
            publishNotification(
                QStringLiteral("Сеанс"),
                QStringLiteral("Срок действия сеанса истек"));
            emit sessionExpired();   // GUI вернёт окно "Аутентификация"
            break;                   // поток завершает работу
        }

        QMutexLocker locker(m_mutex);
        m_cond.wait(m_mutex, 200);
    }

    qDebug() << "Завершение работы потока 1";
}
