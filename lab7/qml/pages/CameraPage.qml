import QtQuick 2.0
import Sailfish.Silica 1.0
import QtMultimedia 5.6

Page {
    id: cameraPage
    objectName: "cameraPage"

    // Массив URL сделанных фотографий
    property var previews: []
    property bool captureBusy: false     // Флаг, показывающий, выполняется ли сейчас фотосъёмка

    // Преобразует обычный путь к файлу в URL формата file://
    function makeFileUrl(path) {
        var value = path ? path.toString() : ""

        // Если путь пустой, возвращаем пустую строку
        if (!value)
            return ""

        if (value.indexOf("file://") === 0)
            return value

        // Добавляем префикс для корректного отображения изображения
        return "file://" + value
    }

    // Добавляет сохранённую фотографию в список миниатюр
    function addPreview(savedPath) {
        if (!savedPath || previews.length >= 3)
            return

        var path = savedPath.toString()
        if (path.indexOf("file://") === 0)  // Удаляем file://, если путь уже содержит этот префикс
            path = path.substring(7)
        var items = previews.slice(0) // Копия массива для QML

        // Добавляем новую фотографию:
        items.push({
            url: makeFileUrl(savedPath), // используется для отображения
            path: path  // используется для работы с файлом и вычисления хэша
        })

        // Обновляем массив фотографий.
        previews = items

        console.log("Фото сохранено:", path, "Количество:", previews.length)

        // Вычисляем и сохраняем SHA-384 фотографии
        if (globalPasswordManager && globalPasswordManager.savePhotoHash) {
            if (!globalPasswordManager.savePhotoHash(path))
                console.warn("Не удалось сохранить SHA-384 фотографии:", path)
        } else {
            console.warn("globalPasswordManager.savePhotoHash недоступен")
        }
    }

    // Останавливает таймер ожидания и разблокирует кнопку камеры
    function finishCapture() {
        captureWatchdog.stop()
        captureBusy = false
    }

    // Останавливает камеру при закрытии страницы
    function stopCamera() {
        // Останавливаем таймер и сбрасываем состояние съёмки
        captureWatchdog.stop()
        captureBusy = false
        if (camera.cameraState === Camera.ActiveState)
            camera.stop()
    }

    // Запускаем камеру после создания страницы.
    Component.onCompleted: camera.start()

    // Останавливаем камеру при уничтожении страницы.
    Component.onDestruction: stopCamera()

    Camera {
        id: camera
        captureMode: Camera.CaptureStillImage // Режим фотографирования
        // Автоматическая настройка баланса белого.
        imageProcessing.whiteBalanceMode: CameraImageProcessing.WhiteBalanceAuto

        // Обработчик успешного сохранения фотографии
        imageCapture {
            onImageSaved: {
                console.log("Файл фотографии сохранён:", path)

                // Добавляем фотографию в список миниатюр и сохраняем её хэш
                cameraPage.addPreview(path)
                cameraPage.finishCapture()
            }

            // Обработчик ошибки во время захвата фотографии
            onCaptureFailed: {
                console.warn("Ошибка захвата фотографии:", message)
                cameraPage.finishCapture()
            }
        }

        // Обработчик ошибок самого устройства камеры
        onError: {
            console.warn("Ошибка камеры:", errorString)
            cameraPage.finishCapture()
        }
    }

    // Элемент отображения видеопотока с камеры
    VideoOutput {
        id: viewfinder
        source: camera
        anchors.fill: parent
        focus: visible
        fillMode: VideoOutput.PreserveAspectCrop
    }

    // Таймер контроля фотосъёмки (на случай ошибок)
       Timer {
        id: captureWatchdog
        interval: 10000 // Максимальное время ожидания завершения съёмки — 10 секунд
        repeat: false
        onTriggered: {
            console.warn("Истекло ожидание завершения фотосъёмки")
            cameraPage.captureBusy = false
        }
    }

    // Кнопка создания фотографии
    IconButton {
        id: captureButton
        icon.source: "image://theme/icon-camera-shutter"
        enabled: previews.length < 3 && !captureBusy && camera.cameraState === Camera.ActiveState
        anchors {
            horizontalCenter: parent.horizontalCenter
            bottom: previewRow.top
            bottomMargin: Theme.paddingLarge
        }

        onClicked: {
            // Защита от повторного нажатия и превышения лимита фотографий
            if (captureBusy || previews.length >= 3)
                return
            var directory = globalPasswordManager.photoDirectory()
            if (!directory) {
                console.warn("Не удалось получить каталог для фотографий")
                return
            }
            // Формируем уникальное имя файла на основе текущего времени
            var path = directory + "/photo_" + Date.now() + ".jpg"

            captureBusy = true
            captureWatchdog.start() // Запускаем таймер контроля операции

            console.log("Запуск фотосъёмки:", path)
            try {
                camera.imageCapture.captureToLocation(path)
            } catch (error) {
                console.warn("Не удалось запустить захват:", error)
                finishCapture()
            }
        }
    }

    // Горизонтальный ряд миниатюр сохранённых фотографий
    Row {
        id: previewRow
        spacing: Theme.paddingSmall
        anchors {
            left: parent.left
            right: parent.right
            bottom: parent.bottom
            margins: Theme.paddingMedium
        }
        height: Theme.itemSizeLarge

        // Создаём элементы Image для каждой фотографии из массива previews
        Repeater {
            model: previews

            Image {
                // Используем URL фотографии для отображения
                source: modelData.url
                width: previewRow.width / 3 - Theme.paddingSmall
                height: previewRow.height
                fillMode: Image.PreserveAspectCrop

                // Загружаем фотографии асинхронно, чтобы не блокировать интерфейс
                asynchronous: true
            }
        }
    }

    // Информация о количестве сделанных фотографий
    Label {
        anchors.top: parent.top
        anchors.horizontalCenter: parent.horizontalCenter
        text: "Снимков: " + previews.length + " / 3"
        color: Theme.secondaryColor
    }
}
