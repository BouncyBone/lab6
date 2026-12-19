import QtQuick 2.0
import Sailfish.Silica 1.0
import QtSensors 5.2
import QtGraphicalEffects 1.0

Page {
    id: photoViewerPage
    objectName: "photoViewerPage"

    property string imagePath: ""     // Путь к файлу фото
    property real currentScale: 1.0   // Текущий масштаб
    property bool mirrored: false     // Флаг зеркалирования

    property real imageBrightness: 0.0
    property bool proximityNear: false
    property real currentIlluminance: 250.0

    // Запись координат в общую SQLite-БД из контекста текущей страницы.
    function recordCoordinateChange(latitude, longitude, altitude) {
       DB.initDB(LocalStorage)
       var note = "Широта: " + Number(latitude).toFixed(6) +
                  "; долгота: " + Number(longitude).toFixed(6) +
                  "; высота: " + Number(altitude).toFixed(2) + " м"
       DB.addAction(LocalStorage, "Изменение координат", note, DB.formatDate(new Date()))
       console.log("Записаны координаты в журнал:", note)
   }

    // Поворот экрана
    OrientationSensor {
        id: orientationSensor
        active: true

        onReadingChanged: {
           if (!reading)
               return

            switch (reading.orientation) {
                case OrientationReading.TopUp:
                    photoViewerPage.allowedOrientations = Orientation.Portrait
                    break

                case OrientationReading.TopDown:
                    photoViewerPage.allowedOrientations = Orientation.PortraitInverted
                    break

                case OrientationReading.LeftUp:
                    photoViewerPage.allowedOrientations = Orientation.Landscape
                    break

                case OrientationReading.RightUp:
                    photoViewerPage.allowedOrientations = Orientation.LandscapeInverted
                    break

                default:
                    break
            }
        }
    }

    // Датчик приближения
    ProximitySensor {
       id: proximitySensor
       active: true

       onReadingChanged: {
           if (reading)
               proximityNear = reading.near
       }
    }

    // Датчик освещенности
    AmbientLightSensor {
        id: ambientLightSensor
        active: true

        onReadingChanged: {
            if (!reading)
                return

            switch (reading.lightLevel) {
            case AmbientLightReading.Dark:
                imageBrightness = -0.5
                break

            case AmbientLightReading.Twilight:
                imageBrightness = -0.3
                break

            case AmbientLightReading.Light:
                imageBrightness = 0.0
                break

            case AmbientLightReading.Bright:
                imageBrightness = 0.3
                break

            case AmbientLightReading.Sunny:
                imageBrightness = 0.5
                break

            default:
                imageBrightness = 0.0
                break
            }
        }
    }

    SilicaFlickable {
        anchors.fill: parent
        contentHeight: parent.height

        // Обработка жестов масштабирования
        PinchArea {
            anchors.fill: parent
            pinch.target: imageItem
            pinch.minimumScale: 0.5
            pinch.maximumScale: 4.0
            onPinchUpdated: currentScale = imageItem.scale
        }

        // Само изображение
        Image {
            id: imageItem
            anchors.centerIn: parent
            source: { // Формирование пути к файлу
                if (!imagePath) {
                    return ""
                } else {
                    if (imagePath.toString().indexOf("file://") === 0) {
                        return imagePath.toString()
                    } else {
                        return "file://" + imagePath
                    }
                }
            }
            fillMode: Image.PreserveAspectFit // Вписываем в экран без обрезки
            scale: currentScale

            // Трансформация для зеркалирования
            transform: Scale {
                origin.x: imageItem.width / 2
                xScale: mirrored ? -1 : 1 // Если mirrored=true, отражаем по горизонтали
                yScale: 1
            }
        }

        BrightnessContrast {
            anchors.centerIn: imageItem
            width: imageItem.width
            height: imageItem.height
            source: imageItem
            brightness: imageBrightness
            visible: imageItem.status === Image.Ready
        }
    }

    // Полупрозрачный слой затемнения поверх всего содержимого страницы.
    Rectangle {
        anchors.fill: parent
        color: "black"
        opacity: proximityNear ? 1.0 : 0.0
        z: 100
    }


    // Панель управления (кнопки масштаба и зеркалирования)
    Column {
        anchors {
            bottom: parent.bottom
            horizontalCenter: parent.horizontalCenter
            bottomMargin: Theme.paddingLarge
        }
        spacing: Theme.paddingMedium

        Row {
            spacing: Theme.paddingLarge
            anchors.horizontalCenter: parent.horizontalCenter

            // Кнопка уменьшения
            IconButton {
                icon.source: "image://theme/icon-m-remove"
                onClicked: currentScale = Math.max(0.5, currentScale - 0.25)
            }

            // Кнопка зеркалирования
            IconButton {
                icon.source: "image://theme/icon-m-refresh"
                highlighted: mirrored
                onClicked: mirrored = !mirrored
            }

            // Кнопка увеличения
            IconButton {
                icon.source: "image://theme/icon-m-add"
                onClicked: currentScale = Math.min(4.0, currentScale + 0.25)
            }
        }
    }

}
