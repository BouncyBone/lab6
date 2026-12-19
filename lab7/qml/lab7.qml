import QtQuick 2.0
import Sailfish.Silica 1.0
import ru.pgu.PasswordManager 1.0
import QtQuick.LocalStorage 2.0
import "pages/JournalDB.js" as JournalDB

ApplicationWindow {
    id: appWindow
    objectName: "appWindow"
    cover: Qt.resolvedUrl("cover/DefaultCoverPage.qml")
    allowedOrientations: Orientation.All

    // Глобальные объекты
    property var passwordManager: globalPasswordManager
    property bool hasPreviousCoordinates: false
    property bool hasPreviousAltitude: false

    property real previousLatitude: 0
    property real previousLongitude: 0
    property real previousAltitude: 0

    //Стартовая страница
    initialPage: Qt.resolvedUrl("pages/Registration.qml")

    Component.onCompleted: {
        console.log("Приложение запущено")
        JournalDB.initDB(LocalStorage)
        locationThread.start()
    }
    Component.onDestruction: {
        locationThread.stop()
    }

    // Сигнал поступает из отдельного потока каждые 5 секунд.
    Connections {
        target: locationThread
        onCoordinatesChanged: {
            var altValid = !isNaN(altitude)
            var altChanged = (altValid !== appWindow.hasPreviousAltitude) ||
                             (altValid && Math.abs(altitude - appWindow.previousAltitude) > 0.1)
            // Первое измерение всегда записывается. Далее координаты сравниваются
            var changed = !appWindow.hasPreviousCoordinates ||
                    Math.abs(latitude - appWindow.previousLatitude) > 0.000001 ||
                    Math.abs(longitude - appWindow.previousLongitude) > 0.000001 ||
                    altChanged

            // Запись в журнал
            if (changed) {
                JournalDB.initDB(LocalStorage)
                var note = "Широта: " + Number(latitude).toFixed(6) +
                           "; долгота: " + Number(longitude).toFixed(6) +
                           "; высота: " + (altValid ? Number(altitude).toFixed(2) + " м" : "н/д")
                JournalDB.addAction(LocalStorage, "Изменение координат", note, JournalDB.formatDate(new Date()))
                console.log("Записаны координаты в журнал:", note)

                // Сохраняем текущее измерение как базовое для следующего сравнения.
                appWindow.previousLatitude = latitude
                appWindow.previousLongitude = longitude
                appWindow.previousAltitude = altValid ? altitude : 0
                appWindow.hasPreviousAltitude = altValid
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
