/****************************************************************************
** Meta object code from reading C++ file 'gldisplaypanel.h'
**
** Created: Wed Jul 24 13:33:56 2013
**      by: The Qt Meta Object Compiler version 63 (Qt 4.8.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "gldisplaypanel.h"
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'gldisplaypanel.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 63
#error "This file was generated using the moc from 4.8.0. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
static const uint qt_meta_data_GLDisplayPanel[] = {

 // content:
       6,       // revision
       0,       // classname
       0,    0, // classinfo
      12,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       6,       // signalCount

 // signals: signature, parameters, type, tag, flags
      18,   16,   15,   15, 0x05,
      37,   16,   15,   15, 0x05,
      56,   16,   15,   15, 0x05,
      79,   75,   15,   15, 0x05,
      99,   16,   15,   15, 0x05,
     120,   16,   15,   15, 0x05,

 // slots: signature, parameters, type, tag, flags
     141,   16,   15,   15, 0x0a,
     157,   16,   15,   15, 0x0a,
     173,   16,   15,   15, 0x0a,
     191,   16,   15,   15, 0x0a,
     209,   16,   15,   15, 0x0a,
     225,   15,   15,   15, 0x0a,

       0        // eod
};

static const char qt_meta_stringdata_GLDisplayPanel[] = {
    "GLDisplayPanel\0\0v\0yAngChange(double)\0"
    "xAngChange(double)\0zoomChange(double)\0"
    "msg\0messageOut(QString)\0xTransChange(double)\0"
    "yTransChange(double)\0modXAng(double)\0"
    "modYAng(double)\0modXTrans(double)\0"
    "modYTrans(double)\0modZoom(double)\0"
    "saveImage()\0"
};

void GLDisplayPanel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        Q_ASSERT(staticMetaObject.cast(_o));
        GLDisplayPanel *_t = static_cast<GLDisplayPanel *>(_o);
        switch (_id) {
        case 0: _t->yAngChange((*reinterpret_cast< double(*)>(_a[1]))); break;
        case 1: _t->xAngChange((*reinterpret_cast< double(*)>(_a[1]))); break;
        case 2: _t->zoomChange((*reinterpret_cast< double(*)>(_a[1]))); break;
        case 3: _t->messageOut((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 4: _t->xTransChange((*reinterpret_cast< double(*)>(_a[1]))); break;
        case 5: _t->yTransChange((*reinterpret_cast< double(*)>(_a[1]))); break;
        case 6: _t->modXAng((*reinterpret_cast< double(*)>(_a[1]))); break;
        case 7: _t->modYAng((*reinterpret_cast< double(*)>(_a[1]))); break;
        case 8: _t->modXTrans((*reinterpret_cast< double(*)>(_a[1]))); break;
        case 9: _t->modYTrans((*reinterpret_cast< double(*)>(_a[1]))); break;
        case 10: _t->modZoom((*reinterpret_cast< double(*)>(_a[1]))); break;
        case 11: _t->saveImage(); break;
        default: ;
        }
    }
}

const QMetaObjectExtraData GLDisplayPanel::staticMetaObjectExtraData = {
    0,  qt_static_metacall 
};

const QMetaObject GLDisplayPanel::staticMetaObject = {
    { &QGLWidget::staticMetaObject, qt_meta_stringdata_GLDisplayPanel,
      qt_meta_data_GLDisplayPanel, &staticMetaObjectExtraData }
};

#ifdef Q_NO_DATA_RELOCATION
const QMetaObject &GLDisplayPanel::getStaticMetaObject() { return staticMetaObject; }
#endif //Q_NO_DATA_RELOCATION

const QMetaObject *GLDisplayPanel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

void *GLDisplayPanel::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_GLDisplayPanel))
        return static_cast<void*>(const_cast< GLDisplayPanel*>(this));
    return QGLWidget::qt_metacast(_clname);
}

int GLDisplayPanel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QGLWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 12)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 12;
    }
    return _id;
}

// SIGNAL 0
void GLDisplayPanel::yAngChange(double _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void GLDisplayPanel::xAngChange(double _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void GLDisplayPanel::zoomChange(double _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void GLDisplayPanel::messageOut(QString _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void GLDisplayPanel::xTransChange(double _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}

// SIGNAL 5
void GLDisplayPanel::yTransChange(double _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}
QT_END_MOC_NAMESPACE
