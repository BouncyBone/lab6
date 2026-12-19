/****************************************************************************
** Meta object code from reading C++ file 'PasswordManager.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.6.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../src/PasswordManager.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'PasswordManager.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.6.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
struct qt_meta_stringdata_PasswordManager_t {
    QByteArrayData data[48];
    char stringdata0[690];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_PasswordManager_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_PasswordManager_t qt_meta_stringdata_PasswordManager = {
    {
QT_MOC_LITERAL(0, 0, 15), // "PasswordManager"
QT_MOC_LITERAL(1, 16, 21), // "failedAttemptsChanged"
QT_MOC_LITERAL(2, 38, 0), // ""
QT_MOC_LITERAL(3, 39, 20), // "attemptsLimitReached"
QT_MOC_LITERAL(4, 60, 5), // "count"
QT_MOC_LITERAL(5, 66, 16), // "attemptsExceeded"
QT_MOC_LITERAL(6, 83, 20), // "sessionExpiredSignal"
QT_MOC_LITERAL(7, 104, 15), // "passwordChanged"
QT_MOC_LITERAL(8, 120, 15), // "passwordCleared"
QT_MOC_LITERAL(9, 136, 20), // "authenticationResult"
QT_MOC_LITERAL(10, 157, 7), // "success"
QT_MOC_LITERAL(11, 165, 11), // "failedCount"
QT_MOC_LITERAL(12, 177, 18), // "fileWriteCompleted"
QT_MOC_LITERAL(13, 196, 8), // "fileName"
QT_MOC_LITERAL(14, 205, 17), // "fileContentLoaded"
QT_MOC_LITERAL(15, 223, 7), // "content"
QT_MOC_LITERAL(16, 231, 12), // "controlError"
QT_MOC_LITERAL(17, 244, 9), // "algorithm"
QT_MOC_LITERAL(18, 254, 14), // "photoHashSaved"
QT_MOC_LITERAL(19, 269, 17), // "photoVerifyResult"
QT_MOC_LITERAL(20, 287, 7), // "message"
QT_MOC_LITERAL(21, 295, 18), // "startSessionThread"
QT_MOC_LITERAL(22, 314, 17), // "stopSessionThread"
QT_MOC_LITERAL(23, 332, 19), // "resetFailedAttempts"
QT_MOC_LITERAL(24, 352, 16), // "showNotification"
QT_MOC_LITERAL(25, 369, 7), // "summary"
QT_MOC_LITERAL(26, 377, 4), // "body"
QT_MOC_LITERAL(27, 382, 11), // "setPassword"
QT_MOC_LITERAL(28, 394, 11), // "newPassword"
QT_MOC_LITERAL(29, 406, 13), // "checkPassword"
QT_MOC_LITERAL(30, 420, 15), // "enteredPassword"
QT_MOC_LITERAL(31, 436, 13), // "clearPassword"
QT_MOC_LITERAL(32, 450, 18), // "writeJournalToFile"
QT_MOC_LITERAL(33, 469, 15), // "readFileContent"
QT_MOC_LITERAL(34, 485, 8), // "filePath"
QT_MOC_LITERAL(35, 494, 16), // "getDocumentsPath"
QT_MOC_LITERAL(36, 511, 23), // "generateAndSavePassword"
QT_MOC_LITERAL(37, 535, 10), // "sourceData"
QT_MOC_LITERAL(38, 546, 11), // "currentSalt"
QT_MOC_LITERAL(39, 558, 15), // "computeFileHash"
QT_MOC_LITERAL(40, 574, 13), // "savePhotoHash"
QT_MOC_LITERAL(41, 588, 14), // "photoDirectory"
QT_MOC_LITERAL(42, 603, 17), // "findReferenceHash"
QT_MOC_LITERAL(43, 621, 15), // "verifyPhotoHash"
QT_MOC_LITERAL(44, 637, 16), // "fileNameFromPath"
QT_MOC_LITERAL(45, 654, 8), // "password"
QT_MOC_LITERAL(46, 663, 11), // "hasPassword"
QT_MOC_LITERAL(47, 675, 14) // "failedAttempts"

    },
    "PasswordManager\0failedAttemptsChanged\0"
    "\0attemptsLimitReached\0count\0"
    "attemptsExceeded\0sessionExpiredSignal\0"
    "passwordChanged\0passwordCleared\0"
    "authenticationResult\0success\0failedCount\0"
    "fileWriteCompleted\0fileName\0"
    "fileContentLoaded\0content\0controlError\0"
    "algorithm\0photoHashSaved\0photoVerifyResult\0"
    "message\0startSessionThread\0stopSessionThread\0"
    "resetFailedAttempts\0showNotification\0"
    "summary\0body\0setPassword\0newPassword\0"
    "checkPassword\0enteredPassword\0"
    "clearPassword\0writeJournalToFile\0"
    "readFileContent\0filePath\0getDocumentsPath\0"
    "generateAndSavePassword\0sourceData\0"
    "currentSalt\0computeFileHash\0savePhotoHash\0"
    "photoDirectory\0findReferenceHash\0"
    "verifyPhotoHash\0fileNameFromPath\0"
    "password\0hasPassword\0failedAttempts"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_PasswordManager[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
      30,   14, // methods
       3,  242, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
      12,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,  164,    2, 0x06 /* Public */,
       3,    1,  165,    2, 0x06 /* Public */,
       5,    0,  168,    2, 0x06 /* Public */,
       6,    0,  169,    2, 0x06 /* Public */,
       7,    0,  170,    2, 0x06 /* Public */,
       8,    0,  171,    2, 0x06 /* Public */,
       9,    2,  172,    2, 0x06 /* Public */,
      12,    2,  177,    2, 0x06 /* Public */,
      14,    1,  182,    2, 0x06 /* Public */,
      16,    1,  185,    2, 0x06 /* Public */,
      18,    2,  188,    2, 0x06 /* Public */,
      19,    2,  193,    2, 0x06 /* Public */,

 // methods: name, argc, parameters, tag, flags
      21,    0,  198,    2, 0x02 /* Public */,
      22,    0,  199,    2, 0x02 /* Public */,
      23,    0,  200,    2, 0x02 /* Public */,
      24,    2,  201,    2, 0x02 /* Public */,
      27,    1,  206,    2, 0x02 /* Public */,
      29,    1,  209,    2, 0x02 /* Public */,
      31,    0,  212,    2, 0x02 /* Public */,
      32,    2,  213,    2, 0x02 /* Public */,
      33,    1,  218,    2, 0x02 /* Public */,
      35,    0,  221,    2, 0x02 /* Public */,
      36,    1,  222,    2, 0x02 /* Public */,
      38,    0,  225,    2, 0x02 /* Public */,
      39,    1,  226,    2, 0x02 /* Public */,
      40,    1,  229,    2, 0x02 /* Public */,
      41,    0,  232,    2, 0x02 /* Public */,
      42,    1,  233,    2, 0x02 /* Public */,
      43,    1,  236,    2, 0x02 /* Public */,
      44,    1,  239,    2, 0x02 /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,    4,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Bool, QMetaType::Int,   10,   11,
    QMetaType::Void, QMetaType::QString, QMetaType::Bool,   13,   10,
    QMetaType::Void, QMetaType::QString,   15,
    QMetaType::Void, QMetaType::QString,   17,
    QMetaType::Void, QMetaType::QString, QMetaType::Bool,   13,   10,
    QMetaType::Void, QMetaType::Bool, QMetaType::QString,   10,   20,

 // methods: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString, QMetaType::QString,   25,   26,
    QMetaType::Void, QMetaType::QString,   28,
    QMetaType::Void, QMetaType::QString,   30,
    QMetaType::Void,
    QMetaType::Bool, QMetaType::QString, QMetaType::QString,   15,   13,
    QMetaType::QString, QMetaType::QString,   34,
    QMetaType::QString,
    QMetaType::QString, QMetaType::QString,   37,
    QMetaType::QString,
    QMetaType::QString, QMetaType::QString,   34,
    QMetaType::Bool, QMetaType::QString,   34,
    QMetaType::QString,
    QMetaType::QString, QMetaType::QString,   13,
    QMetaType::Bool, QMetaType::QString,   34,
    QMetaType::QString, QMetaType::QString,   34,

 // properties: name, type, flags
      45, QMetaType::QString, 0x00495001,
      46, QMetaType::Bool, 0x00495001,
      47, QMetaType::Int, 0x00495001,

 // properties: notify_signal_id
       4,
       4,
       0,

       0        // eod
};

void PasswordManager::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        PasswordManager *_t = static_cast<PasswordManager *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->failedAttemptsChanged(); break;
        case 1: _t->attemptsLimitReached((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 2: _t->attemptsExceeded(); break;
        case 3: _t->sessionExpiredSignal(); break;
        case 4: _t->passwordChanged(); break;
        case 5: _t->passwordCleared(); break;
        case 6: _t->authenticationResult((*reinterpret_cast< bool(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2]))); break;
        case 7: _t->fileWriteCompleted((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< bool(*)>(_a[2]))); break;
        case 8: _t->fileContentLoaded((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 9: _t->controlError((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 10: _t->photoHashSaved((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< bool(*)>(_a[2]))); break;
        case 11: _t->photoVerifyResult((*reinterpret_cast< bool(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2]))); break;
        case 12: _t->startSessionThread(); break;
        case 13: _t->stopSessionThread(); break;
        case 14: _t->resetFailedAttempts(); break;
        case 15: _t->showNotification((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2]))); break;
        case 16: _t->setPassword((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 17: _t->checkPassword((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 18: _t->clearPassword(); break;
        case 19: { bool _r = _t->writeJournalToFile((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = _r; }  break;
        case 20: { QString _r = _t->readFileContent((*reinterpret_cast< const QString(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< QString*>(_a[0]) = _r; }  break;
        case 21: { QString _r = _t->getDocumentsPath();
            if (_a[0]) *reinterpret_cast< QString*>(_a[0]) = _r; }  break;
        case 22: { QString _r = _t->generateAndSavePassword((*reinterpret_cast< const QString(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< QString*>(_a[0]) = _r; }  break;
        case 23: { QString _r = _t->currentSalt();
            if (_a[0]) *reinterpret_cast< QString*>(_a[0]) = _r; }  break;
        case 24: { QString _r = _t->computeFileHash((*reinterpret_cast< const QString(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< QString*>(_a[0]) = _r; }  break;
        case 25: { bool _r = _t->savePhotoHash((*reinterpret_cast< const QString(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = _r; }  break;
        case 26: { QString _r = _t->photoDirectory();
            if (_a[0]) *reinterpret_cast< QString*>(_a[0]) = _r; }  break;
        case 27: { QString _r = _t->findReferenceHash((*reinterpret_cast< const QString(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< QString*>(_a[0]) = _r; }  break;
        case 28: { bool _r = _t->verifyPhotoHash((*reinterpret_cast< const QString(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = _r; }  break;
        case 29: { QString _r = _t->fileNameFromPath((*reinterpret_cast< const QString(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< QString*>(_a[0]) = _r; }  break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        void **func = reinterpret_cast<void **>(_a[1]);
        {
            typedef void (PasswordManager::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PasswordManager::failedAttemptsChanged)) {
                *result = 0;
                return;
            }
        }
        {
            typedef void (PasswordManager::*_t)(int );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PasswordManager::attemptsLimitReached)) {
                *result = 1;
                return;
            }
        }
        {
            typedef void (PasswordManager::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PasswordManager::attemptsExceeded)) {
                *result = 2;
                return;
            }
        }
        {
            typedef void (PasswordManager::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PasswordManager::sessionExpiredSignal)) {
                *result = 3;
                return;
            }
        }
        {
            typedef void (PasswordManager::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PasswordManager::passwordChanged)) {
                *result = 4;
                return;
            }
        }
        {
            typedef void (PasswordManager::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PasswordManager::passwordCleared)) {
                *result = 5;
                return;
            }
        }
        {
            typedef void (PasswordManager::*_t)(bool , int );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PasswordManager::authenticationResult)) {
                *result = 6;
                return;
            }
        }
        {
            typedef void (PasswordManager::*_t)(const QString & , bool );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PasswordManager::fileWriteCompleted)) {
                *result = 7;
                return;
            }
        }
        {
            typedef void (PasswordManager::*_t)(const QString & );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PasswordManager::fileContentLoaded)) {
                *result = 8;
                return;
            }
        }
        {
            typedef void (PasswordManager::*_t)(const QString & );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PasswordManager::controlError)) {
                *result = 9;
                return;
            }
        }
        {
            typedef void (PasswordManager::*_t)(const QString & , bool );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PasswordManager::photoHashSaved)) {
                *result = 10;
                return;
            }
        }
        {
            typedef void (PasswordManager::*_t)(bool , const QString & );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PasswordManager::photoVerifyResult)) {
                *result = 11;
                return;
            }
        }
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty) {
        PasswordManager *_t = static_cast<PasswordManager *>(_o);
        Q_UNUSED(_t)
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< QString*>(_v) = _t->password(); break;
        case 1: *reinterpret_cast< bool*>(_v) = _t->hasPassword(); break;
        case 2: *reinterpret_cast< int*>(_v) = _t->failedAttempts(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
    } else if (_c == QMetaObject::ResetProperty) {
    }
#endif // QT_NO_PROPERTIES
}

const QMetaObject PasswordManager::staticMetaObject = {
    { &QObject::staticMetaObject, qt_meta_stringdata_PasswordManager.data,
      qt_meta_data_PasswordManager,  qt_static_metacall, Q_NULLPTR, Q_NULLPTR}
};


const QMetaObject *PasswordManager::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *PasswordManager::qt_metacast(const char *_clname)
{
    if (!_clname) return Q_NULLPTR;
    if (!strcmp(_clname, qt_meta_stringdata_PasswordManager.stringdata0))
        return static_cast<void*>(const_cast< PasswordManager*>(this));
    return QObject::qt_metacast(_clname);
}

int PasswordManager::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 30)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 30;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 30)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 30;
    }
#ifndef QT_NO_PROPERTIES
   else if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    } else if (_c == QMetaObject::QueryPropertyDesignable) {
        _id -= 3;
    } else if (_c == QMetaObject::QueryPropertyScriptable) {
        _id -= 3;
    } else if (_c == QMetaObject::QueryPropertyStored) {
        _id -= 3;
    } else if (_c == QMetaObject::QueryPropertyEditable) {
        _id -= 3;
    } else if (_c == QMetaObject::QueryPropertyUser) {
        _id -= 3;
    }
#endif // QT_NO_PROPERTIES
    return _id;
}

// SIGNAL 0
void PasswordManager::failedAttemptsChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, Q_NULLPTR);
}

// SIGNAL 1
void PasswordManager::attemptsLimitReached(int _t1)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void PasswordManager::attemptsExceeded()
{
    QMetaObject::activate(this, &staticMetaObject, 2, Q_NULLPTR);
}

// SIGNAL 3
void PasswordManager::sessionExpiredSignal()
{
    QMetaObject::activate(this, &staticMetaObject, 3, Q_NULLPTR);
}

// SIGNAL 4
void PasswordManager::passwordChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 4, Q_NULLPTR);
}

// SIGNAL 5
void PasswordManager::passwordCleared()
{
    QMetaObject::activate(this, &staticMetaObject, 5, Q_NULLPTR);
}

// SIGNAL 6
void PasswordManager::authenticationResult(bool _t1, int _t2)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}

// SIGNAL 7
void PasswordManager::fileWriteCompleted(const QString & _t1, bool _t2)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 7, _a);
}

// SIGNAL 8
void PasswordManager::fileContentLoaded(const QString & _t1)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 8, _a);
}

// SIGNAL 9
void PasswordManager::controlError(const QString & _t1)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 9, _a);
}

// SIGNAL 10
void PasswordManager::photoHashSaved(const QString & _t1, bool _t2)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 10, _a);
}

// SIGNAL 11
void PasswordManager::photoVerifyResult(bool _t1, const QString & _t2)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 11, _a);
}
QT_END_MOC_NAMESPACE
