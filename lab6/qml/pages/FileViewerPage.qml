import QtQuick 2.0
import Sailfish.Silica 1.0

//Страница просмотра содержимого текстового файла

Page {
    id: fileViewerPage
    objectName: "fileViewerPage"
    allowedOrientations: Orientation.All

    property string fileContent: "" //Переменная для содержимого файла
    property string fileName: ""    //Переменная для имени файла

    //пролистываемое меню для длинного текста
    SilicaFlickable {
        anchors.fill: parent
        contentHeight: column.height + Theme.paddingLarge

        Column {
            id: column
            width: parent.width

            PageHeader {
               objectName: "fileViewerHeader"
               title: fileName
            }

            Label { //Формат текста
                width: parent.width
                anchors { left: parent.left; right: parent.right; margins: Theme.horizontalPageMargin }
                text: fileContent
                font.pixelSize: Theme.fontSizeSmall
                wrapMode: Text.WordWrap
            }
        }
    }
}
