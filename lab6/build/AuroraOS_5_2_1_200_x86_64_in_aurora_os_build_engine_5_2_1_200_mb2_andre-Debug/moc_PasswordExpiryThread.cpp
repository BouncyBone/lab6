/****************************************************************************
** Meta object code from reading C++ file 'PasswordExpiryThread.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.6.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../src/PasswordExpiryThread.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'PasswordExpiryThread.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.6.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
struct qt_meta_stringdata_PasswordExpiryThread_t {
    QByteArrayData data[8];
    char stringdata0[96];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_PasswordExpiryThread_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_PasswordExpiryThread_t qt_meta_stringdata_PasswordExpiryThread = {
    {
QT_MOC_LITERAL(0, 0, 20), // "PasswordExpiryThread"
QT_MOC_LITERAL(1, 21, 19), // "warningNotification"
QT_MOC_LITERAL(2, 41, 0), // ""
QT_MOC_LITERAL(3, 42, 4), // "text"
QT_MOC_LITERAL(4, 47, 19), // "expiredNotification"
QT_MOC_LITERAL(5, 67, 15), // "passwordExpired"
QT_MOC_LITERAL(6, 83, 4), // "stop"
QT_MOC_LITERAL(7, 88, 7) // "restart"

    },
    "PasswordExpiryThread\0warningNotification\0"
    "\0text\0expiredNotification\0passwordExpired\0"
    "stop\0restart"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_PasswordExpiryThread[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
       5,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       3,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    1,   39,    2, 0x06 /* Public */,
       4,    1,   42,    2, 0x06 /* Public */,
       5,    0,   45,    2, 0x06 /* Public */,

 // methods: name, argc, parameters, tag, flags
       6,    0,   46,    2, 0x02 /* Public */,
       7,    0,   47,    2, 0x02 /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::QString,    3,
    QMetaType::Void, QMetaType::QString,    3,
    QMetaType::Void,

 // methods: parameters
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void PasswordExpiryThread::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        PasswordExpiryThread *_t = static_cast<PasswordExpiryThread *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->warningNotification((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 1: _t->expiredNotification((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 2: _t->passwordExpired(); break;
        case 3: _t->stop(); break;
        case 4: _t->restart(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        void **func = reinterpret_cast<void **>(_a[1]);
        {
            typedef void (PasswordExpiryThread::*_t)(const QString & );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PasswordExpiryThread::warningNotification)) {
                *result = 0;
                return;
            }
        }
        {
            typedef void (PasswordExpiryThread::*_t)(const QString & );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PasswordExpiryThread::expiredNotification)) {
                *result = 1;
                return;
            }
        }
        {
            typedef void (PasswordExpiryThread::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PasswordExpiryThread::passwordExpired)) {
                *result = 2;
                return;
            }
        }
    }
}

const QMetaObject PasswordExpiryThread::staticMetaObject = {
    { &QThread::staticMetaObject, qt_meta_stringdata_PasswordExpiryThread.data,
      qt_meta_data_PasswordExpiryThread,  qt_static_metacall, Q_NULLPTR, Q_NULLPTR}
};


const QMetaObject *PasswordExpiryThread::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *PasswordExpiryThread::qt_metacast(const char *_clname)
{
    if (!_clname) return Q_NULLPTR;
    if (!strcmp(_clname, qt_meta_stringdata_PasswordExpiryThread.stringdata0))
        return static_cast<void*>(const_cast< PasswordExpiryThread*>(this));
    return QThread::qt_metacast(_clname);
}

int PasswordExpiryThread::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QThread::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 5)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 5;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 5)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 5;
    }
    return _id;
}

// SIGNAL 0
void PasswordExpiryThread::warningNotification(const QString & _t1)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void PasswordExpiryThread::expiredNotification(const QString & _t1)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void PasswordExpiryThread::passwordExpired()
{
    QMetaObject::activate(this, &staticMetaObject, 2, Q_NULLPTR);
}
QT_END_MOC_NAMESPACE
