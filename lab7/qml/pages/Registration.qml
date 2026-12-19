import QtQuick 2.0
import Sailfish.Silica 1.0
import ru.pgu.PasswordManager 1.0
import QtQuick.LocalStorage 2.0
import "JournalDB.js" as DB

Page {
    id: regPage
    objectName: "RegPage"
    allowedOrientations: Orientation.All

    //Текущий режим страницы
    property string currentState: "registration"
    property string regMode: "manual"
    property bool authLocked: false      // блокировка полей на 10 с
    property string generatedPassword: ""

    //Инициализация БД при загрузке страницы
    Component.onCompleted: {
        DB.initDB(LocalStorage)
    }

    // Таймер разблокировки на 10 секунд (C1)
    Timer {
        id: lockTimer
        interval: 10000
        repeat: false
        onTriggered: {
            authLocked = false
            authPasswordField.enabled = true
            checkButton.enabled = true
            console.log("Блокировка ввода снята")
        }
    }

    SilicaFlickable {
        anchors.fill: parent
        contentHeight: column.height + Theme.paddingLarge

        Column {
            id: column
            width: parent.width

            PageHeader {
                title: currentState === "registration" ? "Регистрация" : "Аутентификация"
            }

            //Регистрация
            Column {
                id: registrationColumn
                width: parent.width
                visible: currentState === "registration"

                // Выбор способа задания пароля
                ComboBox {
                   id: modeCombo
                   label: qsTr("Способ задания пароля")
                   currentIndex: regMode === "manual" ? 0 : 1
                   menu: ContextMenu {
                       MenuItem {
                           text: qsTr("Свой пароль")
                           onClicked: regMode = "manual"
                       }
                       MenuItem {
                           text: qsTr("Сгенерировать")
                           onClicked: regMode = "generate"
                       }
                   }
                }

                //Свой пароль
                Column {
                    width: parent.width
                    visible: regMode === "manual"
                    spacing: Theme.paddingMedium

                    //Окно регистрации
                    TextField {
                        id: usernameField
                        label: qsTr("Имя пользователя")
                        placeholderText: qsTr("Введите имя")
                        width: parent.width
                    }
                    //Ввод пароля при регистрации
                    PasswordField {
                        id: regPasswordField
                        label: qsTr("Пароль")
                        placeholderText: qsTr("Минимум 6 символов")
                        width: parent.width
                    }

                    Button {
                        text: qsTr("Зарегистрироваться")
                        anchors.horizontalCenter: parent.horizontalCenter

                        onClicked: {
                            var password = regPasswordField.text

                            //Проверка парольной политики
                            if (password.length < 6) {
                                console.log("Ошибка: пароль должен быть минимум 6 символов")
                                return
                            }

                            //Запись данных в БД и журнал
                            passwordManager.setPassword(password)
                            DB.addAction(LocalStorage, "Регистрация пароля", "Норма", DB.formatDate(new Date()))
                            console.log("Регистрация успешна")
                            //Изменение статуса страницы
                            currentState = "authentication"
                            // Перезапускаем Поток 2
                            expiryThread.restart()
                        }
                    }
            }

                //Вариант с генерацией пароля
                Column {
                   width: parent.width
                   visible: regMode === "generate"
                   spacing: Theme.paddingMedium

                   // Исходные данные для формирования пароля
                   TextField {
                       id: sourceDataField
                       label: qsTr("Исходные данные (имя пользователя)")
                       placeholderText: qsTr("Введите имя")
                       width: parent.width
                   }

                   Button {
                       text: qsTr("Сформировать пароль")
                       anchors.horizontalCenter: parent.horizontalCenter

                       onClicked: {
                           var source = sourceDataField.text.trim()
                           if (source.length === 0) {
                               console.log("Ошибка: введите исходные данные")
                               return
                           }

                           var generated = passwordManager.generateAndSavePassword(source)
                           if (generated && generated.length === 6) {
                               generatedPassword = generated
                           } else {
                               generatedPassword = ""
                               console.log("Ошибка: пароль не сформирован")
                           }

                        }
                    }
                    // Вывод сформированного пароля
                    Label {
                       width: parent.width
                       visible: generatedPassword.length > 0
                       text: qsTr("Сформированный пароль (первые 6 символов SHA-384):")
                       wrapMode: Text.WordWrap
                       color: Theme.secondaryColor
                       horizontalAlignment: Text.AlignHCenter
                    }

                    Label {
                       width: parent.width
                       visible: generatedPassword.length > 0
                       text: generatedPassword
                       font.pixelSize: Theme.fontSizeHuge
                       font.bold: true
                       color: Theme.highlightColor
                       horizontalAlignment: Text.AlignHCenter
                    }

                    Button {
                       text: qsTr("Продолжить")
                       anchors.horizontalCenter: parent.horizontalCenter
                       visible: generatedPassword.length > 0

                       onClicked: {
                           DB.addAction(LocalStorage, "Регистрация пароля","Норма", DB.formatDate(new Date()))
                           currentState = "authentication"
                           // Перезапускаем Поток 2
                           expiryThread.restart()
                       }
                    }
                 }
            }

            //Окно аутентификации
            Column {
                id: authColumn
                width: parent.width
                visible: currentState === "authentication"

                Label {
                    width: parent.width
                    text: qsTr("Введите пароль для входа")
                    horizontalAlignment: Text.AlignHCenter
                }

                PasswordField {
                    id: authPasswordField
                    label: qsTr("Пароль")
                    placeholderText: qsTr("Введите пароль")
                    width: parent.width
                    enabled: !authLocked
                }

                Button {
                    id: checkButton
                    text: qsTr("Проверить пароль")
                    anchors.horizontalCenter: parent.horizontalCenter
                    enabled: !authLocked

                    //Запуск функции проверки пароля по БД
                    onClicked: {
                        var enteredPassword = authPasswordField.text
                        console.log("Вызов PasswordManager.checkPassword()")
                        passwordManager.checkPassword(enteredPassword)
                    }
                }
                Button {
                    text: qsTr("Назад к регистрации")
                    anchors.horizontalCenter: parent.horizontalCenter
                    color: Theme.secondaryColor // Делаем менее заметной
                    visible: !authLocked // Скрываем, пока идет блокировка (по желанию)

                    onClicked: {
                        currentState = "registration"
                        console.log("Возврат на экран регистрации")
                    }
                }

                Label {
                    id: authErrorLabel
                    width: parent.width
                    wrapMode: Text.WordWrap
                    color: Theme.errorColor
                    horizontalAlignment: Text.AlignHCenter
                    visible: false
                }
                Label {
                    id: lockLabel
                    width: parent.width
                    text: qsTr("Ввод заблокирован на 10 секунд")
                    color: Theme.errorColor
                    horizontalAlignment: Text.AlignHCenter
                    visible: authLocked
                }
            }
        }
    }

    //Сигналы для работоспособности функций из C++
    Connections {
        target: passwordManager

        onAuthenticationResult:{
            console.log("Результат аутентификации:", success ? "успешно" : "ошибка")

            //Проверка аутентификации
            if (success) { //Переход на главную страницу
                DB.addAction(LocalStorage, "Аутентификация", "Норма", DB.formatDate(new Date()))
                // После успешной аутентификации запускаем Поток 1
                passwordManager.startSessionThread()
                pageStack.replace(Qt.resolvedUrl("MainPage.qml"))
            } else { //Запись ошибки в журнал
                DB.addAction(LocalStorage, "Аутентификация", "Ошибка", DB.formatDate(new Date()))
                authErrorLabel.text = "Ошибка: неверный пароль!"
                authErrorLabel.visible = true
                authPasswordField.text = ""
                authPasswordField.focus = true

                var errorMsg = qsTr("Ошибка аутентификации (%1/9)").arg(failedCount)
                passwordManager.showNotification("Ошибка аутентификации", errorMsg)
            }
        }

        //N == C1
        onAttemptsLimitReached: {
            authLocked = true
            lockTimer.restart()
        }

        //N == C2
        onAttemptsExceeded: {
            console.log("Достигнут предел попыток — выход")
        }

        onPasswordCleared: {
            DB.addAction(LocalStorage, "Сброс пароля", "Норма", DB.formatDate(new Date()))
            currentState = "registration"
        }
    }

}
