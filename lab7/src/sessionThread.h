#ifndef SESSIONTHREAD_H
#define SESSIONTHREAD_H

#include <QThread>
#include <QMutex>
#include <QWaitCondition>
#include <QDateTime>

// Поток 1: контроль длительности сеанса работы пользователя.
// Создаётся после успешной аутентификации, завершается при возврате
// в окно "Аутентификация" (через stop()).
class SessionThread : public QThread
{
    Q_OBJECT
public:
    explicit SessionThread(QMutex *mutex, QObject *parent = nullptr);
    ~SessionThread();

    void stop();            // корректная остановка потока

    // Временные параметры
    static constexpr qint64 T1 = 600 * 1000;  // 1 минута - окно "Аутентификация"
    static constexpr qint64 T2 = 500 * 1000;  // 50 сек  - предупреждение

signals:
    void warningNotification(const QString &text); // "Срок действия сеанса истекает"
    void expiredNotification(const QString &text); // "Срок действия сеанса истек"
    void sessionExpired();                         // показать окно "Аутентификация"

protected:
    void run() override;

private:
    QMutex   *m_mutex;       // общий мьютекс с Потоком 2
    QWaitCondition m_cond;
    volatile bool m_stop = false;

    // Общий ресурс: чтение времени + публикация уведомления
    qint64 currentMSecs() const;
    void publishNotification(const QString &summary, const QString &body);
};

#endif // SESSIONTHREAD_H
