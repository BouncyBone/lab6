import QtQuick 2.0
import Sailfish.Silica 1.0
import ru.pgu.PasswordManager 1.0
import "pages/JournalDB.js" as JournalDB

ApplicationWindow {
    id: appWindow
    objectName: "appWindow"
    cover: Qt.resolvedUrl("cover/DefaultCoverPage.qml")
    allowedOrientations: Orientation.All

    // Глобальные объекты
    property var passwordManager: globalPasswordManager
    property bool hasPreviousCoordinates: false

    property real previousLatitude: 0
    property real previousLongitude: 0
    property real previousAltitude: 0

    //Стартовая страница
    initialPage: Qt.resolvedUrl("pages/Registration.qml")

    Component.onCompleted: {
        console.log("Приложение запущено")
        locationThread.start()
    }
    Component.onDestruction: {
        locationThread.stop()
    }

    // Сигнал поступает из отдельного потока каждые 5 секунд.
    Connections {
        target: locationThread
        onCoordinatesChanged: {
            // Первое измерение всегда записывается. Далее координаты сравниваются
            var changed = !appWindow.hasPreviousCoordinates ||
                    Math.abs(latitude - appWindow.previousLatitude) > 0.000001 ||
                    Math.abs(longitude - appWindow.previousLongitude) > 0.000001 ||
                    Math.abs(altitude - appWindow.previousAltitude) > 0.1

            // Запись в журнал
            if (changed) {
                // Формируем текст записи с точностью до 6 знаков для координат
                // и до сантиметров для высоты, затем добавляем событие в журнал.
                // Запись выполняется функцией текущей страницы: именно в её
                // QML-контексте доступен объект LocalStorage.
                if (pageStack.currentPage && typeof pageStack.currentPage.recordCoordinateChange === "function") {
                    pageStack.currentPage.recordCoordinateChange(latitude, longitude, altitude)
                } else {
                    console.log("Текущая страница не предоставляет запись координат")
                }

                // Сохраняем текущее измерение как базовое для следующего сравнения.
                appWindow.previousLatitude = latitude
                appWindow.previousLongitude = longitude
                appWindow.previousAltitude = altitude
                appWindow.hasPreviousCoordinates = true

                // Если журнал открыт, обновляем его сразу после записи.
                if (pageStack.currentPage && pageStack.currentPage.objectName === "logPage")
                    pageStack.currentPage.loadLogEntries()
            }
        }
    }

    Connections {
       target: globalPasswordManager

       onSessionExpiredSignal: {
           console.log("Сеанс истёк — переход к аутентификации")

           // Останавливаем камеру, если используется
           if (pageStack.currentPage && pageStack.currentPage.objectName === "cameraPage") {
              pageStack.currentPage.stopCamera()
          }

           // Останавливаем анимации при выходе
           if (pageStack.currentPage && pageStack.currentPage.objectName === "mainPage")
           {
               pageStack.currentPage.stopAnimations()
           }

           // Сбрасываем стек и открываем окно аутентификации
           pageStack.clear()
           pageStack.push(Qt.resolvedUrl("pages/Registration.qml"),{ currentState: "authentication" })
       }
   }
    Connections {
        target: expiryThread

        onPasswordExpired: {
            if (pageStack.currentPage &&
                pageStack.currentPage.objectName === "mainPage") {
                pageStack.currentPage.stopAnimations()
            }

            globalPasswordManager.stopSessionThread()

            pageStack.clear()
            pageStack.push(Qt.resolvedUrl("pages/Registration.qml"),{ currentState: "registration" })
        }
    }
}
