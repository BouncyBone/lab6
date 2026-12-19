import QtQuick 2.0
import Sailfish.Silica 1.0
import ru.pgu.PasswordManager 1.0
import "./pages"

ApplicationWindow {
    id: appWindow
    objectName: "appWindow"
    cover: Qt.resolvedUrl("cover/DefaultCoverPage.qml")
    allowedOrientations: Orientation.All

    // Глобальные объекты
    property var passwordManager: globalPasswordManager

    //Стартовая страница
    initialPage: Qt.resolvedUrl("pages/Registration.qml")

    Component.onCompleted: {
        console.log("Приложение запущено")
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
