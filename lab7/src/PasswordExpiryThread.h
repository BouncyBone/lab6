#ifndef PASSWORDEXPIRYTHREAD_H
#define PASSWORDEXPIRYTHREAD_H

#include <QThread>
#include <QMutex>
#include <QWaitCondition>
#include <QDateTime>

// Поток 2: контроль срока действия пароля пользователя.
// Создаётся сразу после запуска приложения.
class PasswordExpiryThread : public QThread
{
    Q_OBJECT
public:
    explicit PasswordExpiryThread(QMutex *mutex, QObject *parent = nullptr);
    ~PasswordExpiryThread();

    Q_INVOKABLE void stop();
    Q_INVOKABLE void restart();

    static constexpr qint64 T3 = 1200 * 1000;  // 2 минуты - окно "Регистрация"
    static constexpr qint64 T4 = 900  * 1000;  // 1,5 минуты - предупреждение

signals:
    void warningNotification(const QString &text); // "Срок действия пароля истекает"
    void expiredNotification(const QString &text); // "Срок действия пароля истек. Смените пароль"
    void passwordExpired();                        // показать окно "Регистрация"

protected:
    void run() override;

private:
    QMutex *m_mutex;
    QWaitCondition m_cond;
    volatile bool m_stop = false;

    qint64 currentMSecs() const;
    void publishNotification(const QString &summary, const QString &body);
};

#endif // PASSWORDEXPIRYTHREAD_H
