/****************************************************************************
** Meta object code from reading C++ file 'glwidget.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.4.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../glwidget/glwidget.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'glwidget.h' doesn't include <QObject>."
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
struct qt_meta_stringdata_s21__GLWidget_t {
    uint offsetsAndSizes[32];
    char stringdata0[14];
    char stringdata1[20];
    char stringdata2[1];
    char stringdata3[12];
    char stringdata4[19];
    char stringdata5[13];
    char stringdata6[7];
    char stringdata7[6];
    char stringdata8[14];
    char stringdata9[6];
    char stringdata10[22];
    char stringdata11[11];
    char stringdata12[8];
    char stringdata13[9];
    char stringdata14[7];
    char stringdata15[10];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_s21__GLWidget_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_s21__GLWidget_t qt_meta_stringdata_s21__GLWidget = {
    {
        QT_MOC_LITERAL(0, 13),  // "s21::GLWidget"
        QT_MOC_LITERAL(14, 19),  // "rotationTimeUpdated"
        QT_MOC_LITERAL(34, 0),  // ""
        QT_MOC_LITERAL(35, 11),  // "timeSeconds"
        QT_MOC_LITERAL(47, 18),  // "transformRequested"
        QT_MOC_LITERAL(66, 12),  // "UserAction_t"
        QT_MOC_LITERAL(79, 6),  // "action"
        QT_MOC_LITERAL(86, 5),  // "value"
        QT_MOC_LITERAL(92, 13),  // "cameraRotated"
        QT_MOC_LITERAL(106, 5),  // "delta"
        QT_MOC_LITERAL(112, 21),  // "cameraDistanceChanged"
        QT_MOC_LITERAL(134, 10),  // "saveStatus"
        QT_MOC_LITERAL(145, 7),  // "message"
        QT_MOC_LITERAL(153, 8),  // "takeJpeg"
        QT_MOC_LITERAL(162, 6),  // "format"
        QT_MOC_LITERAL(169, 9)   // "recordGif"
    },
    "s21::GLWidget",
    "rotationTimeUpdated",
    "",
    "timeSeconds",
    "transformRequested",
    "UserAction_t",
    "action",
    "value",
    "cameraRotated",
    "delta",
    "cameraDistanceChanged",
    "saveStatus",
    "message",
    "takeJpeg",
    "format",
    "recordGif"
};
#undef QT_MOC_LITERAL
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_s21__GLWidget[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
       8,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       6,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    1,   62,    2, 0x06,    1 /* Public */,
       4,    2,   65,    2, 0x06,    3 /* Public */,
       4,    1,   70,    2, 0x26,    6 /* Public | MethodCloned */,
       8,    1,   73,    2, 0x06,    8 /* Public */,
      10,    1,   76,    2, 0x06,   10 /* Public */,
      11,    1,   79,    2, 0x06,   12 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
      13,    1,   82,    2, 0x0a,   14 /* Public */,
      15,    0,   85,    2, 0x0a,   16 /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::Float,    3,
    QMetaType::Void, 0x80000000 | 5, QMetaType::Float,    6,    7,
    QMetaType::Void, 0x80000000 | 5,    6,
    QMetaType::Void, QMetaType::QVector3D,    9,
    QMetaType::Void, QMetaType::Float,    9,
    QMetaType::Void, QMetaType::QString,   12,

 // slots: parameters
    QMetaType::Void, QMetaType::QString,   14,
    QMetaType::Void,

       0        // eod
};

Q_CONSTINIT const QMetaObject s21::GLWidget::staticMetaObject = { {
    QMetaObject::SuperData::link<QOpenGLWidget::staticMetaObject>(),
    qt_meta_stringdata_s21__GLWidget.offsetsAndSizes,
    qt_meta_data_s21__GLWidget,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_s21__GLWidget_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<GLWidget, std::true_type>,
        // method 'rotationTimeUpdated'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<float, std::false_type>,
        // method 'transformRequested'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<UserAction_t, std::false_type>,
        QtPrivate::TypeAndForceComplete<float, std::false_type>,
        // method 'transformRequested'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<UserAction_t, std::false_type>,
        // method 'cameraRotated'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QVector3D &, std::false_type>,
        // method 'cameraDistanceChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<float, std::false_type>,
        // method 'saveStatus'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'takeJpeg'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'recordGif'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void s21::GLWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<GLWidget *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->rotationTimeUpdated((*reinterpret_cast< std::add_pointer_t<float>>(_a[1]))); break;
        case 1: _t->transformRequested((*reinterpret_cast< std::add_pointer_t<UserAction_t>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<float>>(_a[2]))); break;
        case 2: _t->transformRequested((*reinterpret_cast< std::add_pointer_t<UserAction_t>>(_a[1]))); break;
        case 3: _t->cameraRotated((*reinterpret_cast< std::add_pointer_t<QVector3D>>(_a[1]))); break;
        case 4: _t->cameraDistanceChanged((*reinterpret_cast< std::add_pointer_t<float>>(_a[1]))); break;
        case 5: _t->saveStatus((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 6: _t->takeJpeg((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 7: _t->recordGif(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (GLWidget::*)(float );
            if (_t _q_method = &GLWidget::rotationTimeUpdated; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (GLWidget::*)(UserAction_t , float );
            if (_t _q_method = &GLWidget::transformRequested; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (GLWidget::*)(const QVector3D & );
            if (_t _q_method = &GLWidget::cameraRotated; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (GLWidget::*)(float );
            if (_t _q_method = &GLWidget::cameraDistanceChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (GLWidget::*)(const QString & );
            if (_t _q_method = &GLWidget::saveStatus; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 5;
                return;
            }
        }
    }
}

const QMetaObject *s21::GLWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *s21::GLWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_s21__GLWidget.stringdata0))
        return static_cast<void*>(this);
    if (!strcmp(_clname, "QOpenGLFunctions"))
        return static_cast< QOpenGLFunctions*>(this);
    return QOpenGLWidget::qt_metacast(_clname);
}

int s21::GLWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QOpenGLWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 8)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 8)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 8;
    }
    return _id;
}

// SIGNAL 0
void s21::GLWidget::rotationTimeUpdated(float _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void s21::GLWidget::transformRequested(UserAction_t _t1, float _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 3
void s21::GLWidget::cameraRotated(const QVector3D & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void s21::GLWidget::cameraDistanceChanged(float _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}

// SIGNAL 5
void s21::GLWidget::saveStatus(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
