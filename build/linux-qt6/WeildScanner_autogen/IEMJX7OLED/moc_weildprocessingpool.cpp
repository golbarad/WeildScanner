/****************************************************************************
** Meta object code from reading C++ file 'weildprocessingpool.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.4.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../../weild_processor/weildprocessingpool.h"
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'weildprocessingpool.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.4.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
namespace {
struct qt_meta_stringdata_WeildProcessingPool_t {
    uint offsetsAndSizes[20];
    char stringdata0[20];
    char stringdata1[15];
    char stringdata2[1];
    char stringdata3[29];
    char stringdata4[7];
    char stringdata5[17];
    char stringdata6[20];
    char stringdata7[7];
    char stringdata8[11];
    char stringdata9[8];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_WeildProcessingPool_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_WeildProcessingPool_t qt_meta_stringdata_WeildProcessingPool = {
    {
        QT_MOC_LITERAL(0, 19),  // "WeildProcessingPool"
        QT_MOC_LITERAL(20, 14),  // "imageProcessed"
        QT_MOC_LITERAL(35, 0),  // ""
        QT_MOC_LITERAL(36, 28),  // "FrameSynchronizer::DualFrame"
        QT_MOC_LITERAL(65, 6),  // "frames"
        QT_MOC_LITERAL(72, 16),  // "measurementReady"
        QT_MOC_LITERAL(89, 19),  // "WeildDetect::Result"
        QT_MOC_LITERAL(109, 6),  // "result"
        QT_MOC_LITERAL(116, 10),  // "diagnostic"
        QT_MOC_LITERAL(127, 7)   // "message"
    },
    "WeildProcessingPool",
    "imageProcessed",
    "",
    "FrameSynchronizer::DualFrame",
    "frames",
    "measurementReady",
    "WeildDetect::Result",
    "result",
    "diagnostic",
    "message"
};
#undef QT_MOC_LITERAL
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_WeildProcessingPool[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
       3,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       3,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    1,   32,    2, 0x06,    1 /* Public */,
       5,    1,   35,    2, 0x06,    3 /* Public */,
       8,    1,   38,    2, 0x06,    5 /* Public */,

 // signals: parameters
    QMetaType::Void, 0x80000000 | 3,    4,
    QMetaType::Void, 0x80000000 | 6,    7,
    QMetaType::Void, QMetaType::QString,    9,

       0        // eod
};

Q_CONSTINIT const QMetaObject WeildProcessingPool::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_WeildProcessingPool.offsetsAndSizes,
    qt_meta_data_WeildProcessingPool,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_WeildProcessingPool_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<WeildProcessingPool, std::true_type>,
        // method 'imageProcessed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<FrameSynchronizer::DualFrame, std::false_type>,
        // method 'measurementReady'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<WeildDetect::Result, std::false_type>,
        // method 'diagnostic'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<QString, std::false_type>
    >,
    nullptr
} };

void WeildProcessingPool::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<WeildProcessingPool *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->imageProcessed((*reinterpret_cast< std::add_pointer_t<FrameSynchronizer::DualFrame>>(_a[1]))); break;
        case 1: _t->measurementReady((*reinterpret_cast< std::add_pointer_t<WeildDetect::Result>>(_a[1]))); break;
        case 2: _t->diagnostic((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
        case 0:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< FrameSynchronizer::DualFrame >(); break;
            }
            break;
        case 1:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< WeildDetect::Result >(); break;
            }
            break;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (WeildProcessingPool::*)(FrameSynchronizer::DualFrame );
            if (_t _q_method = &WeildProcessingPool::imageProcessed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (WeildProcessingPool::*)(WeildDetect::Result );
            if (_t _q_method = &WeildProcessingPool::measurementReady; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (WeildProcessingPool::*)(QString );
            if (_t _q_method = &WeildProcessingPool::diagnostic; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
    }
}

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
