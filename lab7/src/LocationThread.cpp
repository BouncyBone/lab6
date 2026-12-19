#include "LocationThread.h"

#include <QDebug>
#include <QGeoPositionInfo>
#include <QGeoPositionInfoSource>

LocationThread::LocationThread(QObject *parent): QThread(parent)
{
}

LocationThread::~LocationThread()
{
    stop();
    wait();
}

void LocationThread::stop()
{
    requestInterruption();
    quit();
}

void LocationThread::run()
{
    // Источник создаётся в рабочем потоке.
    QGeoPositionInfoSource *source = QGeoPositionInfoSource::createDefaultSource(nullptr);

    if (!source) {
        qWarning() << "Не удалось создать источник геопозиционирования";
        return;
    }

    // Интервал обновления координат — 5 секунд.
    source->setUpdateInterval(5000);
    source->setPreferredPositioningMethods(QGeoPositionInfoSource::AllPositioningMethods);

    connect(source,
            static_cast<void (QGeoPositionInfoSource::*)(QGeoPositionInfoSource::Error)>(&QGeoPositionInfoSource::error),
            source,
            [](QGeoPositionInfoSource::Error err) {
                qWarning() << "Ошибка источника геопозиционирования:" << err;
            });

    // Обрабатываем каждое обновление в рабочем потоке, проверяем корректность
    // и передаём широту, долготу и высоту в основной поток сигналом.
    connect(source,
            &QGeoPositionInfoSource::positionUpdated,
            source,
            [this](const QGeoPositionInfo &info) {

                if (!info.isValid())
                    return;

                const QGeoCoordinate coordinate = info.coordinate();
                if (!coordinate.isValid())
                    return;

                emit coordinatesChanged(
                    coordinate.latitude(),
                    coordinate.longitude(),
                    coordinate.altitude()
                    );
            });

    source->startUpdates();

    exec();

    source->stopUpdates();
    delete source;
}
