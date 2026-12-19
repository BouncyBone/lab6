import QtQuick 2.0
import Sailfish.Silica 1.0
import ru.pgu.PasswordManager 1.0
import QtQuick.LocalStorage 2.0
import Sailfish.Pickers 1.0
import "JournalDB.js" as DB

Page {
    id: mainPage
    objectName: "mainPage"
    allowedOrientations: Orientation.All

    //Переменные для таймеров
    property real currentangle: 0
    property real currentScale: 1.0
    property bool scalingUp: true
    property bool mvleft: true
    property real offset: 0
    //Глобальная структура
    property var passwordManager: globalPasswordManager

    //Остановка анимаций
    function stopAnimations() {
        greentimer.running = false
        redtimer.running = false
        yellowtimer.running = false
        console.log("Анимации остановлены")
    }

    //Запуск анимаций
    function startAnimations() {
        greentimer.running = true
        redtimer.running = true
        yellowtimer.running = true
        console.log("Анимации запущены")
    }

    //Инициализация БД при загрузке страницы
    Component.onCompleted: {
        DB.initDB(LocalStorage)
    }

    //Заголовок
    PageHeader {
        objectName: "pageHeader"
        title: qsTr("lr6")

        extraContent.children: [
            IconButton {
                objectName: "aboutButton"
                icon.source: "image://theme/icon-m-about"
                anchors.verticalCenter: parent.verticalCenter
                onClicked: pageStack.push(Qt.resolvedUrl("AboutPage.qml"))
            }
        ]
    }

    //Верхнее вытягиваемое меню
    SilicaFlickable {
        anchors.fill: parent

        PullDownMenu {
            MenuItem {
                text: qsTr("Журнал")
                onClicked: {
                    pageStack.push(Qt.resolvedUrl("LogPage.qml"))
                }
            }

            MenuItem {
                text: qsTr("Сброс пароля")
                onClicked: {
                    passwordManager.clearPassword()
                    pageStack.replace(Qt.resolvedUrl("Registration.qml"))
                    console.log("Сброс пароля")
                    expiryThread.stop()
                }
            }

            MenuItem {
                text: qsTr("Отключение анимации")
                onClicked: {
                    stopAnimations()
                }
            }

            MenuItem {
                text: qsTr("Включение анимации")
                onClicked: {
                    startAnimations()
                }
            }

            // Открывает окно камеры
            MenuItem {
                text: qsTr("Камера")
                onClicked: pageStack.push(Qt.resolvedUrl("CameraPage.qml"))
            }

            // Открывает системный выбор файлов
            MenuItem {
                text: qsTr("Файлы")
                onClicked: pageStack.push(filePickerPage)
            }

            MenuItem {
                text: qsTr("Выход")
                onClicked: {
                    stopAnimations()
                    DB.addAction(LocalStorage, "Завершение сеанса", "Норма", DB.formatDate(new Date()))
                    console.log("Завершение сеанса")
                    passwordManager.stopSessionThread()   //Завершение Потока 1
                    pageStack.replace(Qt.resolvedUrl("Registration.qml"), { currentState: "authentication" })
                }
            }
        }
    }

    // Зелёный прямоугольник — вверху
    Rectangle {
        id: greenrect
        width: 500
        height: 160
        color: "green"
        anchors.top: parent.top
        anchors.topMargin: 100
        anchors.horizontalCenter: parent.horizontalCenter

        //Функция вращения
        transform: [
            Rotation {// Вращение прямоугольника
                origin.x: width / 3
                origin.y: height / 2
                axis { x: 0; y: 1; z: 0 }//Относительно оси y
                angle: currentangle //Изменяется по таймеру
            }
        ]

        Label {
            text: "Фарафонов А.Е. \n22ПИ1 \n22ПИ212"
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.verticalCenter: parent.verticalCenter
            color: "white"
            font.pixelSize: 30
        }
    }

    // Красный прямоугольник — по центру
    Rectangle {
        id: redrect
        width: 500
        height: 160
        color: "red"
        anchors.centerIn: parent

        //Функция изменения размера
        transform: [
            Scale {
                id: scaleTransform
                origin.x: redrect.width / 2
                origin.y: redrect.height / 2
                xScale: currentScale //Переменная меняется в таймере
                yScale: currentScale
            }
        ]

        Label {
            id: centerText
            text: "Фарафонов А.Е. \n22ПИ1 \n22ПИ212"
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.verticalCenter: parent.verticalCenter
            color: "white"
            font.pixelSize: 30
        }
    }

    // Жёлтый прямоугольник — внизу
    Rectangle {
        id: yellowrect
        width: 500
        height: 160
        color: "yellow"
        anchors.bottom: parent.bottom
        anchors.bottomMargin: 100
        x: (parent.width - width) / 2

        //Функция смещения
        transform: [
            Translate {
                x: offset
            }
        ]

        Label {
            id: bottom_text
            text: "Фарафонов А.Е. \n22ПИ1 \n22ПИ212"
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.verticalCenter: parent.verticalCenter
            color: "black"
            font.pixelSize: 30
        }
    }

    //Таймер для действий зеленого прямоугольника
    Timer {
        id: greentimer
        interval: 50
        repeat: true
        running: true
        onTriggered: {
            currentangle = (currentangle + 5)
        }
    }

    //Таймер для действий красного прямоугольника
    Timer {
        id: redtimer
        interval: 50
        repeat: true
        running: true
        onTriggered: {
            if (scalingUp) {
                currentScale += 0.02
                if (currentScale >= 2.0) {
                    currentScale = 2.0
                    scalingUp = false
                }
            } else {
                currentScale -= 0.02
                if (currentScale <= 1.0) {
                    currentScale = 1.0
                    scalingUp = true
                }
            }
        }
    }

    //Таймер для действий желтого прямоугольника
    Timer {
        id: yellowtimer
        interval: 50
        repeat: true
        running: true
        onTriggered: {
            if (mvleft) {
                if (yellowrect.x >= 0) {
                    yellowrect.x -= 5
                } else {
                    mvleft = false
                }
            } else {
                if (yellowrect.x < (parent.width - yellowrect.width)) {
                    yellowrect.x += 5
                } else {
                    mvleft = true
                }
            }
        }
    }

    // Компонент для выбора фото из файловой системы (использует системный FilePicker)
    Component {
        id: filePickerPage
        FilePickerPage {
            title: "Выберите фото"
            nameFilters: ["*.jpg", "*.jpeg", "*.png"] // Показываем только картинки

            // Срабатывает, когда пользователь выбрал файл
            onSelectedContentPropertiesChanged: {
                if (!selectedContentProperties) {
                    console.warn("FilePicker: свойства выбранного файла отсутствуют")
                    return
                }

                var path = selectedContentProperties.filePath
                if (!path) {
                    console.warn("FilePicker: выбранный файл не содержит filePath")
                    return
                }

                console.log("Выбран файл:", path)
                if (globalPasswordManager.verifyPhotoHash(path)) {
                    pageStack.push(Qt.resolvedUrl("PhotoViewerPage.qml"),
                                   { imagePath: path.toString() })
                } else {
                    console.warn("Фотография не прошла проверку SHA-384")
                }
            }
        }
    }
}
