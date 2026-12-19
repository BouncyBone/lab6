import QtQuick 2.0
import Sailfish.Silica 1.0
import Sailfish.Pickers 1.0
import ru.pgu.PasswordManager 1.0
import QtQuick.LocalStorage 2.0
import "JournalDB.js" as DB // JavaScript-модуль для работы с БД

//Страница журнала событий пользователя

Page {
    id: logPage
    objectName: "logPage"
    allowedOrientations: Orientation.All

    //ListModel - модель для хранения записей журнала
    ListModel {
        id: logModel
    }

    //Инициализации при загрузке страницы
    Component.onCompleted: {
        DB.initDB(LocalStorage)
        loadLogEntries()
        console.log("Страница журнала загружена")
    }

    //Дополнение числа ведущим нулём для формата
    function padZero(num) {
        return num < 10 ? "0" + num : "" + num
    }

    //Загрузка записи журнала из БД в ListModel
    function loadLogEntries() {
        logModel.clear() //Очистка модели
        var entries = DB.getActions(LocalStorage) //Запрос данных из БД
        for (var i = 0; i < entries.length; i++) {
            logModel.append({   //Поля таблицы
                action: entries[i].actions,
                note: entries[i].note,
                date: entries[i].date
            })
        }
        console.log("Журнал обновлен, записей: " + logModel.count)
    }

    //Запись журнала в файл
    function writeToFile() {
        //Переменные для имени файла
        var now = new Date()
        var day = padZero(now.getDate())
        var month = padZero(now.getMonth() + 1)
        var year = now.getFullYear().toString().slice(-2)
        var hours = padZero(now.getHours())
        var minutes = padZero(now.getMinutes())
        var seconds = padZero(now.getSeconds())

        var fileName = "rg_" + day + month + year + hours + minutes + seconds + ".txt" //Итоговое имя файла

        //Формирование содержимого файла
        var content = ""
        for (var i = 0; i < logModel.count; i++) {
            var entry = logModel.get(i)
            content += entry.date + " " + entry.action + " " + entry.note + "\n"
        }

        console.log("Запись в файл: " + fileName)
        passwordManager.writeJournalToFile(content, fileName)

        //Обновление журнала после записи
        DB.clearRG(LocalStorage)    //Очистка содержимого
        DB.addAction(LocalStorage, "Запись в файл", "Норма " + fileName, DB.formatDate(new Date()))
        loadLogEntries()    // // Обновляем отображение
        console.log("Журнал сохранен в файл: " + fileName)
    }

    //Открывает страницу выбора файла для просмотра
    function viewFile() {
        pageStack.push(pickerPage)
    }

    //Компонент выбора файла (FilePickerPage)
    Component {
        id: pickerPage
        FilePickerPage {
            title: "Выберите файл журнала"
            nameFilters: ["*.txt"]

            onSelectedContentChanged: {
                if (selectedContent) {
                    // Преобразуем URL в путь файловой системы
                    var fileUrl = selectedContent.toString()
                    var filePath = fileUrl
                    if (fileUrl.indexOf("file://") === 0) {
                        filePath = filePath.substring(7)
                    }

                    console.log("Выбран файл: " + filePath)
                    //Читаем содержимое файла через C++-бэкенд
                    var content = passwordManager.readFileContent(filePath)
                    console.log("Содержимое прочитано, длина: " + content.length)

                    // Извлекаем имя файла из пути
                    var parts = filePath.split('/')
                    var fileName = parts[parts.length - 1]

                    // Используем replace вместо pop/push для плавного перехода
                    pageStack.replace(Qt.resolvedUrl("FileViewerPage.qml"), {
                        fileContent: content,
                        fileName: fileName
                    })
                }
            }
        }
    }

    // Прокручиваемая область для списка записей
    SilicaFlickable {
        anchors.fill: parent
        contentHeight: column.height + Theme.paddingLarge

        //Вытягиваемое верхнее меню
        PullDownMenu {
            MenuItem {
                text: qsTr("Запись в файл")
                onClicked: {
                    var dialog = pageStack.push(acceptDialog)
                    dialog.accepted.connect(function() {
                        writeToFile()
                    })
                }
            }

            MenuItem {
                text: qsTr("Просмотр файла")
                onClicked: {
                    viewFile()
                }
            }

            MenuItem {
                text: qsTr("Обновить")
                onClicked: {
                    loadLogEntries()
                }
            }
        }

        Column {
            id: column
            width: parent.width

            PageHeader {
                title: qsTr("Журнал событий")
            }

            // Список записей журнала
            SilicaListView {
                id: listView
                width: parent.width
                height: parent.height - column.y - Theme.paddingLarge
                model: logModel

                // Шаблон отображения одной записи
                delegate: ListItem {
                    width: parent.width

                    Column {
                        anchors {
                            left: parent.left
                            right: parent.right
                            margins: Theme.horizontalPageMargin
                        }
                        spacing: Theme.paddingSmall

                        // Дата и время события
                        Label {
                            text: date
                            color: Theme.secondaryColor
                            font.pixelSize: Theme.fontSizeExtraSmall
                        }

                        //Действие и подробности
                        Label {
                            text: action + " - " + note
                            font.pixelSize: Theme.fontSizeSmall
                            wrapMode: Text.WordWrap
                            width: parent.width
                        }

                        // Разделительная линия между записями
                        Rectangle {
                            width: parent.width
                            height: 1
                            color: Theme.secondaryColor
                            opacity: 0.2
                        }
                    }
                }

                // Декоратор для индикации прокрутки
                VerticalScrollDecorator {
                    flickable: listView
                }
            }
        }
    }

    //Диалог подтверждения перед записью журнала в файл
    Component {
        id: acceptDialog
        Dialog {
            canAccept: true

            DialogHeader {
                title: "Подтверждение записи"
                acceptText: "Записать"
                cancelText: "Отмена"
            }
        }
    }
}
