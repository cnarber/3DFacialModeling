/****************************************************************************
** Meta object code from reading C++ file 'mainwindow.h'
**
** Created: Wed Feb 26 11:17:18 2014
**      by: The Qt Meta Object Compiler version 63 (Qt 4.8.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "mainwindow.h"
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'mainwindow.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 63
#error "This file was generated using the moc from 4.8.0. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
static const uint qt_meta_data_MainWindow[] = {

 // content:
       6,       // revision
       0,       // classname
       0,    0, // classinfo
      12,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: signature, parameters, type, tag, flags
      16,   12,   11,   11, 0x0a,
      36,   12,   11,   11, 0x0a,
      67,   57,   11,   11, 0x0a,
     140,  113,   11,   11, 0x0a,
     225,   57,   11,   11, 0x0a,
     277,  271,   11,   11, 0x0a,
     317,   11,   11,   11, 0x0a,
     337,  333,   11,   11, 0x0a,
     353,   11,   11,   11, 0x0a,
     374,  370,   11,   11, 0x0a,
     401,  399,   11,   11, 0x0a,
     429,   11,   11,   11, 0x0a,

       0        // eod
};

static const char qt_meta_stringdata_MainWindow[] = {
    "MainWindow\0\0val\0setNewFace(QString)\0"
    "setNewMFace(QString)\0ind,x,y,z\0"
    "setNewXYZFaceCoords(int,double,double,double)\0"
    "x1,y1,z1,x2,y2,z2,x3,y3,z3\0"
    "setNewAlignCoordsAll(double,double,double,double,double,double,double,"
    "double,double)\0"
    "setNewAlignCoordsAt(int,double,double,double)\0"
    "x,y,z\0setNewAlignCoords(double,double,double)\0"
    "changeFaceInd()\0ind\0setFaceInd(int)\0"
    "saveFacePoints()\0msg\0updateStatusMsg(QString)\0"
    "b\0toggleVertexSelection(bool)\0"
    "updateAlignValues()\0"
};

void MainWindow::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        Q_ASSERT(staticMetaObject.cast(_o));
        MainWindow *_t = static_cast<MainWindow *>(_o);
        switch (_id) {
        case 0: _t->setNewFace((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 1: _t->setNewMFace((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 2: _t->setNewXYZFaceCoords((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< double(*)>(_a[2])),(*reinterpret_cast< double(*)>(_a[3])),(*reinterpret_cast< double(*)>(_a[4]))); break;
        case 3: _t->setNewAlignCoordsAll((*reinterpret_cast< double(*)>(_a[1])),(*reinterpret_cast< double(*)>(_a[2])),(*reinterpret_cast< double(*)>(_a[3])),(*reinterpret_cast< double(*)>(_a[4])),(*reinterpret_cast< double(*)>(_a[5])),(*reinterpret_cast< double(*)>(_a[6])),(*reinterpret_cast< double(*)>(_a[7])),(*reinterpret_cast< double(*)>(_a[8])),(*reinterpret_cast< double(*)>(_a[9]))); break;
        case 4: _t->setNewAlignCoordsAt((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< double(*)>(_a[2])),(*reinterpret_cast< double(*)>(_a[3])),(*reinterpret_cast< double(*)>(_a[4]))); break;
        case 5: _t->setNewAlignCoords((*reinterpret_cast< double(*)>(_a[1])),(*reinterpret_cast< double(*)>(_a[2])),(*reinterpret_cast< double(*)>(_a[3]))); break;
        case 6: _t->changeFaceInd(); break;
        case 7: _t->setFaceInd((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 8: _t->saveFacePoints(); break;
        case 9: _t->updateStatusMsg((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 10: _t->toggleVertexSelection((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 11: _t->updateAlignValues(); break;
        default: ;
        }
    }
}

const QMetaObjectExtraData MainWindow::staticMetaObjectExtraData = {
    0,  qt_static_metacall 
};

const QMetaObject MainWindow::staticMetaObject = {
    { &QMainWindow::staticMetaObject, qt_meta_stringdata_MainWindow,
      qt_meta_data_MainWindow, &staticMetaObjectExtraData }
};

#ifdef Q_NO_DATA_RELOCATION
const QMetaObject &MainWindow::getStaticMetaObject() { return staticMetaObject; }
#endif //Q_NO_DATA_RELOCATION

const QMetaObject *MainWindow::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

void *MainWindow::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_MainWindow))
        return static_cast<void*>(const_cast< MainWindow*>(this));
    return QMainWindow::qt_metacast(_clname);
}

int MainWindow::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 12)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 12;
    }
    return _id;
}
QT_END_MOC_NAMESPACE
