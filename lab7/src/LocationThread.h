#ifndef LOCATIONTHREAD_H
#define LOCATIONTHREAD_H

#include <QThread>

// Отдельный поток получения координат устройства.
class LocationThread : public QThread
{
    Q_OBJECT

public:
    explicit LocationThread(QObject *parent = nullptr);
    ~LocationThread() override;

    Q_INVOKABLE void stop();

signals:
    void coordinatesChanged(double latitude, double longitude, double altitude);

protected:
    void run() override;
};

#endif
