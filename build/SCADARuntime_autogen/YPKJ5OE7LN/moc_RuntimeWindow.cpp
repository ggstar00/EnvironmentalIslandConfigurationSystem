/****************************************************************************
** Meta object code from reading C++ file 'RuntimeWindow.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.7.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/ui/RuntimeWindow.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'RuntimeWindow.h' doesn't include <QObject>."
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
struct qt_meta_stringdata_CLASSRuntimeWindowENDCLASS_t {};
constexpr auto qt_meta_stringdata_CLASSRuntimeWindowENDCLASS = QtMocHelpers::stringData(
    "RuntimeWindow",
    "runtimeStarted",
    "",
    "runtimeStopped",
    "displayChanged",
    "displayName",
    "alarmOccurred",
    "message",
    "dataRefreshed",
    "tagValueChanged",
    "tagName",
    "value",
    "onStartRuntime",
    "onStopRuntime",
    "onLoadProject",
    "onCloseProject",
    "onShowDisplay",
    "onPreviousDisplay",
    "onNextDisplay",
    "onShowAlarms",
    "onAcknowledgeAlarm",
    "onAcknowledgeAllAlarms",
    "onShowTrends",
    "onShowHistory",
    "onExportData",
    "onUpdateDisplay",
    "onAlarmStateChanged",
    "onCommunicationError",
    "onSystemStatusUpdate",
    "updateStatusBar",
    "updateRuntimeData",
    "onProjectLoaded",
    "Project*",
    "project",
    "onError"
);
#else  // !QT_MOC_HAS_STRINGDATA
#error "qtmochelpers.h not found or too old."
#endif // !QT_MOC_HAS_STRINGDATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSRuntimeWindowENDCLASS[] = {

 // content:
      12,       // revision
       0,       // classname
       0,    0, // classinfo
      27,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       6,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,  176,    2, 0x06,    1 /* Public */,
       3,    0,  177,    2, 0x06,    2 /* Public */,
       4,    1,  178,    2, 0x06,    3 /* Public */,
       6,    1,  181,    2, 0x06,    5 /* Public */,
       8,    0,  184,    2, 0x06,    7 /* Public */,
       9,    2,  185,    2, 0x06,    8 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
      12,    0,  190,    2, 0x0a,   11 /* Public */,
      13,    0,  191,    2, 0x0a,   12 /* Public */,
      14,    0,  192,    2, 0x0a,   13 /* Public */,
      15,    0,  193,    2, 0x0a,   14 /* Public */,
      16,    0,  194,    2, 0x0a,   15 /* Public */,
      17,    0,  195,    2, 0x0a,   16 /* Public */,
      18,    0,  196,    2, 0x0a,   17 /* Public */,
      19,    0,  197,    2, 0x0a,   18 /* Public */,
      20,    0,  198,    2, 0x0a,   19 /* Public */,
      21,    0,  199,    2, 0x0a,   20 /* Public */,
      22,    0,  200,    2, 0x0a,   21 /* Public */,
      23,    0,  201,    2, 0x0a,   22 /* Public */,
      24,    0,  202,    2, 0x0a,   23 /* Public */,
      25,    0,  203,    2, 0x08,   24 /* Private */,
      26,    0,  204,    2, 0x08,   25 /* Private */,
      27,    0,  205,    2, 0x08,   26 /* Private */,
      28,    0,  206,    2, 0x08,   27 /* Private */,
      29,    0,  207,    2, 0x08,   28 /* Private */,
      30,    0,  208,    2, 0x08,   29 /* Private */,
      31,    1,  209,    2, 0x08,   30 /* Private */,
      34,    1,  212,    2, 0x08,   32 /* Private */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,    5,
    QMetaType::Void, QMetaType::QString,    7,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString, QMetaType::QVariant,   10,   11,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 32,   33,
    QMetaType::Void, QMetaType::QString,    7,

       0        // eod
};

Q_CONSTINIT const QMetaObject RuntimeWindow::staticMetaObject = { {
    QMetaObject::SuperData::link<QMainWindow::staticMetaObject>(),
    qt_meta_stringdata_CLASSRuntimeWindowENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSRuntimeWindowENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSRuntimeWindowENDCLASS_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<RuntimeWindow, std::true_type>,
        // method 'runtimeStarted'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'runtimeStopped'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'displayChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'alarmOccurred'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'dataRefreshed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'tagValueChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QVariant &, std::false_type>,
        // method 'onStartRuntime'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onStopRuntime'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onLoadProject'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onCloseProject'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onShowDisplay'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onPreviousDisplay'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onNextDisplay'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onShowAlarms'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onAcknowledgeAlarm'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onAcknowledgeAllAlarms'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onShowTrends'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onShowHistory'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onExportData'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onUpdateDisplay'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onAlarmStateChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onCommunicationError'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onSystemStatusUpdate'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'updateStatusBar'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'updateRuntimeData'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onProjectLoaded'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<Project *, std::false_type>,
        // method 'onError'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>
    >,
    nullptr
} };

void RuntimeWindow::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<RuntimeWindow *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->runtimeStarted(); break;
        case 1: _t->runtimeStopped(); break;
        case 2: _t->displayChanged((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 3: _t->alarmOccurred((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 4: _t->dataRefreshed(); break;
        case 5: _t->tagValueChanged((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QVariant>>(_a[2]))); break;
        case 6: _t->onStartRuntime(); break;
        case 7: _t->onStopRuntime(); break;
        case 8: _t->onLoadProject(); break;
        case 9: _t->onCloseProject(); break;
        case 10: _t->onShowDisplay(); break;
        case 11: _t->onPreviousDisplay(); break;
        case 12: _t->onNextDisplay(); break;
        case 13: _t->onShowAlarms(); break;
        case 14: _t->onAcknowledgeAlarm(); break;
        case 15: _t->onAcknowledgeAllAlarms(); break;
        case 16: _t->onShowTrends(); break;
        case 17: _t->onShowHistory(); break;
        case 18: _t->onExportData(); break;
        case 19: _t->onUpdateDisplay(); break;
        case 20: _t->onAlarmStateChanged(); break;
        case 21: _t->onCommunicationError(); break;
        case 22: _t->onSystemStatusUpdate(); break;
        case 23: _t->updateStatusBar(); break;
        case 24: _t->updateRuntimeData(); break;
        case 25: _t->onProjectLoaded((*reinterpret_cast< std::add_pointer_t<Project*>>(_a[1]))); break;
        case 26: _t->onError((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (RuntimeWindow::*)();
            if (_t _q_method = &RuntimeWindow::runtimeStarted; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (RuntimeWindow::*)();
            if (_t _q_method = &RuntimeWindow::runtimeStopped; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (RuntimeWindow::*)(const QString & );
            if (_t _q_method = &RuntimeWindow::displayChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (RuntimeWindow::*)(const QString & );
            if (_t _q_method = &RuntimeWindow::alarmOccurred; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (RuntimeWindow::*)();
            if (_t _q_method = &RuntimeWindow::dataRefreshed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (RuntimeWindow::*)(const QString & , const QVariant & );
            if (_t _q_method = &RuntimeWindow::tagValueChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 5;
                return;
            }
        }
    }
}

const QMetaObject *RuntimeWindow::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *RuntimeWindow::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSRuntimeWindowENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QMainWindow::qt_metacast(_clname);
}

int RuntimeWindow::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 27)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 27;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 27)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 27;
    }
    return _id;
}

// SIGNAL 0
void RuntimeWindow::runtimeStarted()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void RuntimeWindow::runtimeStopped()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void RuntimeWindow::displayChanged(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void RuntimeWindow::alarmOccurred(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void RuntimeWindow::dataRefreshed()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void RuntimeWindow::tagValueChanged(const QString & _t1, const QVariant & _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}
QT_WARNING_POP
