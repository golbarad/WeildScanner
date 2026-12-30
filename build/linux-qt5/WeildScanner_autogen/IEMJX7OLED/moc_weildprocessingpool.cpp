/****************************************************************************
** Meta object code from reading C++ file 'weildprocessingpool.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.13)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../../weild_processor/weildprocessingpool.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'weildprocessingpool.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.13. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_WeildProcessingPool_t {
    QByteArrayData data[10];
    char stringdata0[135];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_WeildProcessingPool_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_WeildProcessingPool_t qt_meta_stringdata_WeildProcessingPool = {
    {
QT_MOC_LITERAL(0, 0, 19), // "WeildProcessingPool"
QT_MOC_LITERAL(1, 20, 14), // "imageProcessed"
QT_MOC_LITERAL(2, 35, 0), // ""
QT_MOC_LITERAL(3, 36, 28), // "FrameSynchronizer::DualFrame"
QT_MOC_LITERAL(4, 65, 6), // "frames"
QT_MOC_LITERAL(5, 72, 16), // "measurementReady"
QT_MOC_LITERAL(6, 89, 19), // "WeildDetect::Result"
QT_MOC_LITERAL(7, 109, 6), // "result"
QT_MOC_LITERAL(8, 116, 10), // "diagnostic"
QT_MOC_LITERAL(9, 127, 7) // "message"

    },
    "WeildProcessingPool\0imageProcessed\0\0"
    "FrameSynchronizer::DualFrame\0frames\0"
    "measurementReady\0WeildDetect::Result\0"
    "result\0diagnostic\0message"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_WeildProcessingPool[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       3,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       3,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    1,   29,    2, 0x06 /* Public */,
       5,    1,   32,    2, 0x06 /* Public */,
       8,    1,   35,    2, 0x06 /* Public */,

 // signals: parameters
    QMetaType::Void, 0x80000000 | 3,    4,
    QMetaType::Void, 0x80000000 | 6,    7,
    QMetaType::Void, QMetaType::QString,    9,

       0        // eod
};

void WeildProcessingPool::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<WeildProcessingPool *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->imageProcessed((*reinterpret_cast< FrameSynchronizer::DualFrame(*)>(_a[1]))); break;
        case 1: _t->measurementReady((*reinterpret_cast< WeildDetect::Result(*)>(_a[1]))); break;
        case 2: _t->diagnostic((*reinterpret_cast< QString(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 0:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< FrameSynchronizer::DualFrame >(); break;
            }
            break;
        case 1:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< WeildDetect::Result >(); break;
            }
            break;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (WeildProcessingPool::*)(FrameSynchronizer::DualFrame );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&WeildProcessingPool::imageProcessed)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (WeildProcessingPool::*)(WeildDetect::Result );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&WeildProcessingPool::measurementReady)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (WeildProcessingPool::*)(QString );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&WeildProcessingPool::diagnostic)) {
                *result = 2;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject WeildProcessingPool::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_WeildProcessingPool.data,
    qt_meta_data_WeildProcessingPool,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *WeildProcessingPool::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *WeildProcessingPool::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_WeildProcessingPool.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int WeildProcessingPool::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 3)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 3)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    }
    return _id;
}

// SIGNAL 0
void WeildProcessingPool::imageProcessed(FrameSynchronizer::DualFrame _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void WeildProcessingPool::measurementReady(WeildDetect::Result _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void WeildProcessingPool::diagnostic(QString _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
