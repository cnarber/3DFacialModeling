/****************************************************************************
** Meta object code from reading C++ file 'gldisplaypanel.h'
**
** Created: Fri Mar 13 14:38:41 2015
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
      43,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
      12,       // signalCount

 // signals: signature, parameters, type, tag, flags
      18,   16,   15,   15, 0x05,
      37,   16,   15,   15, 0x05,
      56,   16,   15,   15, 0x05,
      79,   75,   15,   15, 0x05,
      99,   16,   15,   15, 0x05,
     120,   16,   15,   15, 0x05,
     141,   16,   15,   15, 0x05,
     173,  163,   15,   15, 0x05,
     220,  214,   15,   15, 0x05,
     260,  163,   15,   15, 0x05,
     333,  306,   15,   15, 0x05,
     422,  418,   15,   15, 0x05,

 // slots: signature, parameters, type, tag, flags
     441,   15,   15,   15, 0x0a,
     461,  459,   15,   15, 0x0a,
     483,   15,   15,   15, 0x0a,
     499,   15,   15,   15, 0x0a,
     528,   16,   15,   15, 0x0a,
     544,   16,   15,   15, 0x0a,
     560,   16,   15,   15, 0x0a,
     578,   16,   15,   15, 0x0a,
     596,   16,   15,   15, 0x0a,
     612,   16,   15,   15, 0x0a,
     631,   15,   15,   15, 0x0a,
     651,   16,   15,   15, 0x0a,
     670,   16,   15,   15, 0x0a,
     689,   16,   15,   15, 0x0a,
     708,  459,   15,   15, 0x0a,
     734,  459,   15,   15, 0x0a,
     758,  459,   15,   15, 0x0a,
     782,  459,   15,   15, 0x0a,
     803,   16,   15,   15, 0x0a,
     829,   15,   15,   15, 0x0a,
     838,   15,   15,   15, 0x0a,
     851,   15,   15,   15, 0x0a,
     864,  459,   15,   15, 0x0a,
     885,  459,   15,   15, 0x0a,
     910,   15,   15,   15, 0x0a,
     926,   15,   15,   15, 0x0a,
     944,  459,   15,   15, 0x0a,
     965,  459,   15,   15, 0x0a,
     986,  459,   15,   15, 0x0a,
    1009,  459,   15,   15, 0x0a,
    1031,   15,   15,   15, 0x0a,

       0        // eod
};

static const char qt_meta_stringdata_GLDisplayPanel[] = {
    "GLDisplayPanel\0\0v\0yAngChange(double)\0"
    "xAngChange(double)\0zoomChange(double)\0"
    "msg\0messageOut(QString)\0xTransChange(double)\0"
    "yTransChange(double)\0modDepthColor(double)\0"
    "ind,x,y,z\0newXYZCoordsAt(int,double,double,double)\0"
    "x,y,z\0newXYZAlignCoords(double,double,double)\0"
    "newXYZAlignCoordsAt(int,double,double,double)\0"
    "x1,y1,z1,x2,y2,z2,x3,y3,z3\0"
    "newXYZAlignCoordsAll(double,double,double,double,double,double,double,"
    "double,double)\0"
    "ind\0updateFaceInd(int)\0smoothTriangles()\0"
    "b\0toggleLightMove(bool)\0resetLightPos()\0"
    "changeDepthSmoothFactor(int)\0"
    "modXAng(double)\0modYAng(double)\0"
    "modXTrans(double)\0modYTrans(double)\0"
    "modZoom(double)\0tweakDepth(double)\0"
    "updateSTASMPoints()\0modFPointX(double)\0"
    "modFPointY(double)\0modFPointZ(double)\0"
    "updateSmoothShading(bool)\0"
    "updateShowNormals(bool)\0updateShowScanned(bool)\0"
    "updateShowMesh(bool)\0updateFPDeviation(double)\0"
    "smooth()\0savePoints()\0loadPoints()\0"
    "changeUseColor(bool)\0changeEdgeEnhanced(bool)\0"
    "smoothScanned()\0simplifyScanned()\0"
    "changeCurvXUse(bool)\0changeCurvYUse(bool)\0"
    "changeCurvMagUse(bool)\0toggleAlignment(bool)\0"
    "rotateScan()\0"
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
        case 6: _t->modDepthColor((*reinterpret_cast< double(*)>(_a[1]))); break;
        case 7: _t->newXYZCoordsAt((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< double(*)>(_a[2])),(*reinterpret_cast< double(*)>(_a[3])),(*reinterpret_cast< double(*)>(_a[4]))); break;
        case 8: _t->newXYZAlignCoords((*reinterpret_cast< double(*)>(_a[1])),(*reinterpret_cast< double(*)>(_a[2])),(*reinterpret_cast< double(*)>(_a[3]))); break;
        case 9: _t->newXYZAlignCoordsAt((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< double(*)>(_a[2])),(*reinterpret_cast< double(*)>(_a[3])),(*reinterpret_cast< double(*)>(_a[4]))); break;
        case 10: _t->newXYZAlignCoordsAll((*reinterpret_cast< double(*)>(_a[1])),(*reinterpret_cast< double(*)>(_a[2])),(*reinterpret_cast< double(*)>(_a[3])),(*reinterpret_cast< double(*)>(_a[4])),(*reinterpret_cast< double(*)>(_a[5])),(*reinterpret_cast< double(*)>(_a[6])),(*reinterpret_cast< double(*)>(_a[7])),(*reinterpret_cast< double(*)>(_a[8])),(*reinterpret_cast< double(*)>(_a[9]))); break;
        case 11: _t->updateFaceInd((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 12: _t->smoothTriangles(); break;
        case 13: _t->toggleLightMove((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 14: _t->resetLightPos(); break;
        case 15: _t->changeDepthSmoothFactor((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 16: _t->modXAng((*reinterpret_cast< double(*)>(_a[1]))); break;
        case 17: _t->modYAng((*reinterpret_cast< double(*)>(_a[1]))); break;
        case 18: _t->modXTrans((*reinterpret_cast< double(*)>(_a[1]))); break;
        case 19: _t->modYTrans((*reinterpret_cast< double(*)>(_a[1]))); break;
        case 20: _t->modZoom((*reinterpret_cast< double(*)>(_a[1]))); break;
        case 21: _t->tweakDepth((*reinterpret_cast< double(*)>(_a[1]))); break;
        case 22: _t->updateSTASMPoints(); break;
        case 23: _t->modFPointX((*reinterpret_cast< double(*)>(_a[1]))); break;
        case 24: _t->modFPointY((*reinterpret_cast< double(*)>(_a[1]))); break;
        case 25: _t->modFPointZ((*reinterpret_cast< double(*)>(_a[1]))); break;
        case 26: _t->updateSmoothShading((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 27: _t->updateShowNormals((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 28: _t->updateShowScanned((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 29: _t->updateShowMesh((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 30: _t->updateFPDeviation((*reinterpret_cast< double(*)>(_a[1]))); break;
        case 31: _t->smooth(); break;
        case 32: _t->savePoints(); break;
        case 33: _t->loadPoints(); break;
        case 34: _t->changeUseColor((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 35: _t->changeEdgeEnhanced((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 36: _t->smoothScanned(); break;
        case 37: _t->simplifyScanned(); break;
        case 38: _t->changeCurvXUse((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 39: _t->changeCurvYUse((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 40: _t->changeCurvMagUse((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 41: _t->toggleAlignment((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 42: _t->rotateScan(); break;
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
        if (_id < 43)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 43;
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

// SIGNAL 6
void GLDisplayPanel::modDepthColor(double _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}

// SIGNAL 7
void GLDisplayPanel::newXYZCoordsAt(int _t1, double _t2, double _t3, double _t4)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)), const_cast<void*>(reinterpret_cast<const void*>(&_t4)) };
    QMetaObject::activate(this, &staticMetaObject, 7, _a);
}

// SIGNAL 8
void GLDisplayPanel::newXYZAlignCoords(double _t1, double _t2, double _t3)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)) };
    QMetaObject::activate(this, &staticMetaObject, 8, _a);
}

// SIGNAL 9
void GLDisplayPanel::newXYZAlignCoordsAt(int _t1, double _t2, double _t3, double _t4)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)), const_cast<void*>(reinterpret_cast<const void*>(&_t4)) };
    QMetaObject::activate(this, &staticMetaObject, 9, _a);
}

// SIGNAL 10
void GLDisplayPanel::newXYZAlignCoordsAll(double _t1, double _t2, double _t3, double _t4, double _t5, double _t6, double _t7, double _t8, double _t9)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)), const_cast<void*>(reinterpret_cast<const void*>(&_t4)), const_cast<void*>(reinterpret_cast<const void*>(&_t5)), const_cast<void*>(reinterpret_cast<const void*>(&_t6)), const_cast<void*>(reinterpret_cast<const void*>(&_t7)), const_cast<void*>(reinterpret_cast<const void*>(&_t8)), const_cast<void*>(reinterpret_cast<const void*>(&_t9)) };
    QMetaObject::activate(this, &staticMetaObject, 10, _a);
}

// SIGNAL 11
void GLDisplayPanel::updateFaceInd(int _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 11, _a);
}
QT_END_MOC_NAMESPACE
