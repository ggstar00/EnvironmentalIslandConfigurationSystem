/****************************************************************************
** Meta object code from reading C++ file 'DesignerGraphicsView.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.7.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/modules/designer/DesignerGraphicsView.h"
#include <QtCore/qmetatype.h>
#include <QtCore/QList>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'DesignerGraphicsView.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.7.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {

#ifdef QT_MOC_HAS_STRINGDATA
struct qt_meta_stringdata_CLASSDesignerGraphicsViewENDCLASS_t {};
constexpr auto qt_meta_stringdata_CLASSDesignerGraphicsViewENDCLASS = QtMocHelpers::stringData(
    "DesignerGraphicsView",
    "elementDropped",
    "",
    "elementType",
    "position",
    "sceneClicked",
    "deleteKeyPressed",
    "selectionChanged",
    "selectAllRequested",
    "mousePositionChanged",
    "elementsDragStarted",
    "QList<quintptr>",
    "itemIds",
    "QMap<quintptr,QPointF>",
    "startPositions",
    "elementsDragFinished",
    "endPositions",
    "keyboardMoveRequested",
    "offset"
);
#else  // !QT_MOC_HAS_STRINGDATA
#error "qtmochelpers.h not found or too old."
#endif // !QT_MOC_HAS_STRINGDATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSDesignerGraphicsViewENDCLASS[] = {

 // content:
      12,       // revision
       0,       // classname
       0,    0, // classinfo
       9,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       9,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    2,   68,    2, 0x06,    1 /* Public */,
       5,    1,   73,    2, 0x06,    4 /* Public */,
       6,    0,   76,    2, 0x06,    6 /* Public */,
       7,    0,   77,    2, 0x06,    7 /* Public */,
       8,    0,   78,    2, 0x06,    8 /* Public */,
       9,    1,   79,    2, 0x06,    9 /* Public */,
      10,    2,   82,    2, 0x06,   11 /* Public */,
      15,    3,   87,    2, 0x06,   14 /* Public */,
      17,    2,   94,    2, 0x06,   18 /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::Int, QMetaType::QPointF,    3,    4,
    QMetaType::Void, QMetaType::QPointF,    4,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QPointF,    4,
    QMetaType::Void, 0x80000000 | 11, 0x80000000 | 13,   12,   14,
    QMetaType::Void, 0x80000000 | 11, 0x80000000 | 13, 0x80000000 | 13,   12,   14,   16,
    QMetaType::Void, 0x80000000 | 11, QMetaType::QPointF,   12,   18,

       0        // eod
};

Q_CONSTINIT const QMetaObject DesignerGraphicsView::staticMetaObject = { {
    QMetaObject::SuperData::link<QGraphicsView::staticMetaObject>(),
    qt_meta_stringdata_CLASSDesignerGraphicsViewENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSDesignerGraphicsViewENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSDesignerGraphicsViewENDCLASS_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<DesignerGraphicsView, std::true_type>,
        // method 'elementDropped'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QPointF &, std::false_type>,
        // method 'sceneClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QPointF &, std::false_type>,
        // method 'deleteKeyPressed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'selectionChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'selectAllRequested'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'mousePositionChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QPointF &, std::false_type>,
        // method 'elementsDragStarted'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QList<quintptr> &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QMap<quintptr,QPointF> &, std::false_type>,
        // method 'elementsDragFinished'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QList<quintptr> &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QMap<quintptr,QPointF> &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QMap<quintptr,QPointF> &, std::false_type>,
        // method 'keyboardMoveRequested'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QList<quintptr> &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QPointF &, std::false_type>
    >,
    nullptr
} };

void DesignerGraphicsView::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<DesignerGraphicsView *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->elementDropped((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QPointF>>(_a[2]))); break;
        case 1: _t->sceneClicked((*reinterpret_cast< std::add_pointer_t<QPointF>>(_a[1]))); break;
        case 2: _t->deleteKeyPressed(); break;
        case 3: _t->selectionChanged(); break;
        case 4: _t->selectAllRequested(); break;
        case 5: _t->mousePositionChanged((*reinterpret_cast< std::add_pointer_t<QPointF>>(_a[1]))); break;
        case 6: _t->elementsDragStarted((*reinterpret_cast< std::add_pointer_t<QList<quintptr>>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QMap<quintptr,QPointF>>>(_a[2]))); break;
        case 7: _t->elementsDragFinished((*reinterpret_cast< std::add_pointer_t<QList<quintptr>>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QMap<quintptr,QPointF>>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<QMap<quintptr,QPointF>>>(_a[3]))); break;
        case 8: _t->keyboardMoveRequested((*reinterpret_cast< std::add_pointer_t<QList<quintptr>>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QPointF>>(_a[2]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (DesignerGraphicsView::*)(int , const QPointF & );
            if (_t _q_method = &DesignerGraphicsView::elementDropped; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (DesignerGraphicsView::*)(const QPointF & );
            if (_t _q_method = &DesignerGraphicsView::sceneClicked; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (DesignerGraphicsView::*)();
            if (_t _q_method = &DesignerGraphicsView::deleteKeyPressed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (DesignerGraphicsView::*)();
            if (_t _q_method = &DesignerGraphicsView::selectionChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (DesignerGraphicsView::*)();
            if (_t _q_method = &DesignerGraphicsView::selectAllRequested; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (DesignerGraphicsView::*)(const QPointF & );
            if (_t _q_method = &DesignerGraphicsView::mousePositionChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (DesignerGraphicsView::*)(const QList<quintptr> & , const QMap<quintptr,QPointF> & );
            if (_t _q_method = &DesignerGraphicsView::elementsDragStarted; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 6;
                return;
            }
        }
        {
            using _t = void (DesignerGraphicsView::*)(const QList<quintptr> & , const QMap<quintptr,QPointF> & , const QMap<quintptr,QPointF> & );
            if (_t _q_method = &DesignerGraphicsView::elementsDragFinished; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 7;
                return;
            }
        }
        {
            using _t = void (DesignerGraphicsView::*)(const QList<quintptr> & , const QPointF & );
            if (_t _q_method = &DesignerGraphicsView::keyboardMoveRequested; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 8;
                return;
            }
        }
    }
}

const QMetaObject *DesignerGraphicsView::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *DesignerGraphicsView::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSDesignerGraphicsViewENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QGraphicsView::qt_metacast(_clname);
}

int DesignerGraphicsView::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QGraphicsView::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 9)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 9;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 9)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 9;
    }
    return _id;
}

// SIGNAL 0
void DesignerGraphicsView::elementDropped(int _t1, const QPointF & _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void DesignerGraphicsView::sceneClicked(const QPointF & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void DesignerGraphicsView::deleteKeyPressed()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void DesignerGraphicsView::selectionChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void DesignerGraphicsView::selectAllRequested()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void DesignerGraphicsView::mousePositionChanged(const QPointF & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}

// SIGNAL 6
void DesignerGraphicsView::elementsDragStarted(const QList<quintptr> & _t1, const QMap<quintptr,QPointF> & _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}

// SIGNAL 7
void DesignerGraphicsView::elementsDragFinished(const QList<quintptr> & _t1, const QMap<quintptr,QPointF> & _t2, const QMap<quintptr,QPointF> & _t3)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t3))) };
    QMetaObject::activate(this, &staticMetaObject, 7, _a);
}

// SIGNAL 8
void DesignerGraphicsView::keyboardMoveRequested(const QList<quintptr> & _t1, const QPointF & _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 8, _a);
}
QT_WARNING_POP
