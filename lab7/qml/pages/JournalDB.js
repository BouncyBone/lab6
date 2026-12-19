// JournalDB.js — модуль для работы с журналом действий (БД bd2)

.pragma library

var db = null; //Глобальная переменная - ссылка на открытое подключение к БД

function openDB(localStorage) { //Открывает подключение к локальной SQLite-БД
    if (db !== null) return db;

    if (!localStorage) { //Обработка ошибки открытия БД
        console.log("Ошибка: LocalStorage не передан");
        return null;
    }

    db = localStorage.openDatabaseSync("bd2", "1.0", "Журнал действий", 100000);
    return db;
}

//Инициализация таблицы и заполнение справочника действий
function initDB(localStorage) {
    var db = openDB(localStorage);
    if (!db) {
        console.log("Не удалось открыть БД");
        return;
    }

    db.transaction(function(tx) {
        //Создание таблицы справочника действий
        tx.executeSql('CREATE TABLE IF NOT EXISTS t_actions (id INTEGER PRIMARY KEY, actions TEXT)');
        //Создание таблицы журнала
        tx.executeSql('CREATE TABLE IF NOT EXISTS t_rg (id INTEGER PRIMARY KEY AUTOINCREMENT, id_a INTEGER, note TEXT, date TEXT)');

        //Проверяем, пуст ли справочник действий
        var rs = tx.executeSql('SELECT COUNT(*) AS cnt FROM t_actions');
        if (rs.rows.item(0).cnt === 0) {
            // Заполняем справочник предопределёнными действиями
            tx.executeSql('INSERT INTO t_actions (id, actions) VALUES (1, "Регистрация пароля")');
            tx.executeSql('INSERT INTO t_actions (id, actions) VALUES (2, "Аутентификация")');
            tx.executeSql('INSERT INTO t_actions (id, actions) VALUES (3, "Сброс пароля")');
            tx.executeSql('INSERT INTO t_actions (id, actions) VALUES (4, "Завершение сеанса")');
            tx.executeSql('INSERT INTO t_actions (id, actions) VALUES (5, "Запись в файл")');
            console.log("Таблица t_actions заполнена");
        }

        // Миграция существующей БД: добавляем действие независимо от того,
        // был ли справочник заполнен в предыдущей версии приложения.
        tx.executeSql('INSERT OR IGNORE INTO t_actions (id, actions) VALUES (6, "Изменение координат")');
    });
    console.log("БД журнала инициализирована");
}

//Получение ID действия по его названию через запрос к БД
function getActionId(localStorage, actionName) {
    var db = openDB(localStorage);
    var actionId = null;

    // Если база ещё не была инициализирована страницей приложения,
    // возвращаем null вместо обращения к отсутствующему подключению.
    if (!db) return null;

    db.readTransaction(function(tx) {
        var rs = tx.executeSql('SELECT id FROM t_actions WHERE actions = ?',[actionName]);
        if (rs.rows.length > 0)
            actionId = rs.rows.item(0).id;
    });

    return actionId;
}

//Добавляет запись в журнал (таблица t_rg)
function addAction(localStorage, actionName, note, date) {
    var db = openDB(localStorage);
    if (!db) return;

    // Получаем ID действия по названию через запрос к БД
    var id_a = getActionId(localStorage, actionName);
    if (id_a === null) {
        console.log("Ошибка: не удалось получить ID для действия - " + actionName);
        return;
    }

    db.transaction(function(tx) {
        tx.executeSql('INSERT INTO t_rg (id_a, note, date) VALUES (?, ?, ?)', [id_a, note, date]);
        console.log("Добавлено действие: " + actionName + " (id=" + id_a + "), note=" + note);
    });
}

//Извлекает все записи журнала (возвращает с названиями действий)
function getActions(localStorage) {
    var db = openDB(localStorage);
    if (!db) return [];

    var results = [];
    // JOIN: связываем код действия (id_a) с названием (actions) из справочника
    db.readTransaction(function(tx) {
        var rs = tx.executeSql(
            'SELECT rg.id, rg.id_a, rg.note, rg.date, a.actions ' +
            'FROM t_rg rg JOIN t_actions a ON rg.id_a = a.id ORDER BY rg.id DESC'
        );
        for (var i = 0; i < rs.rows.length; i++) {
            results.push(rs.rows.item(i));
        }
    });
    console.log("Загружено записей журнала: " + results.length);
    return results;
}

//Очищает все записи журнала (таблица t_rg)
function clearRG(localStorage) {
    var db = openDB(localStorage);
    if (!db) return;

    db.transaction(function(tx) {
        tx.executeSql('DELETE FROM t_rg');
        console.log("Журнал очищен");
    });
}

//Форматирование даты в строку для отображения в журнале
function formatDate(date) {
    var months = ["Jan", "Feb", "Mar", "Apr", "May", "Jun",
                  "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"];
    var d = (date.getDate() < 10 ? "0" : "") + date.getDate();
    var m = months[date.getMonth()];
    var y = date.getFullYear();
    var hh = (date.getHours() < 10 ? "0" : "") + date.getHours();
    var mm = (date.getMinutes() < 10 ? "0" : "") + date.getMinutes();
    var ss = (date.getSeconds() < 10 ? "0" : "") + date.getSeconds();
    return d + " " + m + " " + y + " " + hh + ":" + mm + ":" + ss;
}

//Форматирование имени файла для сохранения в журнал
function formatFileName(date) {
    var dd = (date.getDate() < 10 ? "0" : "") + date.getDate();
    var mm = (date.getMonth() + 1 < 10 ? "0" : "") + (date.getMonth() + 1);
    var yy = (date.getFullYear() % 100 < 10 ? "0" : "") + (date.getFullYear() % 100);
    var hh = (date.getHours() < 10 ? "0" : "") + date.getHours();
    var mins = (date.getMinutes() < 10 ? "0" : "") + date.getMinutes();
    var ss = (date.getSeconds() < 10 ? "0" : "") + date.getSeconds();
    var fileName = "rg_" + dd + mm + yy + hh + mins + ss + ".txt";
    console.log("Сгенерировано имя файла: " + fileName);
    return fileName;
}
