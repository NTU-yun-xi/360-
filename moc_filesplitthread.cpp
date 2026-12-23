/****************************************************************************
** Meta object code from reading C++ file 'filesplitthread.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.9.8)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "Thread/filesplitthread.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'filesplitthread.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.9.8. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_FileSplitThread_t {
    QByteArrayData data[8];
    char stringdata0[88];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_FileSplitThread_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_FileSplitThread_t qt_meta_stringdata_FileSplitThread = {
    {
QT_MOC_LITERAL(0, 0, 15), // "FileSplitThread"
QT_MOC_LITERAL(1, 16, 10), // "onFileLose"
QT_MOC_LITERAL(2, 27, 0), // ""
QT_MOC_LITERAL(3, 28, 10), // "FILECHECK*"
QT_MOC_LITERAL(4, 39, 9), // "fileCheck"
QT_MOC_LITERAL(5, 49, 13), // "onFileSuccess"
QT_MOC_LITERAL(6, 63, 12), // "FILESUCCESS*"
QT_MOC_LITERAL(7, 76, 11) // "fileSuccess"

    },
    "FileSplitThread\0onFileLose\0\0FILECHECK*\0"
    "fileCheck\0onFileSuccess\0FILESUCCESS*\0"
    "fileSuccess"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_FileSplitThread[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
       2,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    1,   24,    2, 0x08 /* Private */,
       5,    1,   27,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void, 0x80000000 | 3,    4,
    QMetaType::Void, 0x80000000 | 6,    7,

       0        // eod
};

void FileSplitThread::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        FileSplitThread *_t = static_cast<FileSplitThread *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->onFileLose((*reinterpret_cast< FILECHECK*(*)>(_a[1]))); break;
        case 1: _t->onFileSuccess((*reinterpret_cast< FILESUCCESS*(*)>(_a[1]))); break;
        default: ;
        }
    }
}

const QMetaObject FileSplitThread::staticMetaObject = {
    { &QThread::staticMetaObject, qt_meta_stringdata_FileSplitThread.data,
      qt_meta_data_FileSplitThread,  qt_static_metacall, nullptr, nullptr}
};


const QMetaObject *FileSplitThread::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *FileSplitThread::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_FileSplitThread.stringdata0))
        return static_cast<void*>(this);
    return QThread::qt_metacast(_clname);
}

int FileSplitThread::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QThread::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 2)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 2;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 2)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 2;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
