import QtQuick 2.0
import Sailfish.Silica 1.0

Page {
    id: photoViewerPage
    objectName: "photoViewerPage"

    property string imagePath: ""     // Путь к файлу фото
    property real currentScale: 1.0   // Текущий масштаб
    property bool mirrored: false     // Флаг зеркалирования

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
