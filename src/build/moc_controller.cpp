/****************************************************************************
** Meta object code from reading C++ file 'controller.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.4.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../controller/controller.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'controller.h' doesn't include <QObject>."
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
struct qt_meta_stringdata_s21__Controller_t {
    uint offsetsAndSizes[102];
    char stringdata0[16];
    char stringdata1[20];
    char stringdata2[1];
    char stringdata3[23];
    char stringdata4[23];
    char stringdata5[6];
    char stringdata6[25];
    char stringdata7[19];
    char stringdata8[21];
    char stringdata9[23];
    char stringdata10[20];
    char stringdata11[19];
    char stringdata12[18];
    char stringdata13[6];
    char stringdata14[22];
    char stringdata15[12];
    char stringdata16[21];
    char stringdata17[13];
    char stringdata18[7];
    char stringdata19[16];
    char stringdata20[16];
    char stringdata21[24];
    char stringdata22[15];
    char stringdata23[5];
    char stringdata24[27];
    char stringdata25[18];
    char stringdata26[20];
    char stringdata27[9];
    char stringdata28[25];
    char stringdata29[8];
    char stringdata30[19];
    char stringdata31[22];
    char stringdata32[22];
    char stringdata33[23];
    char stringdata34[25];
    char stringdata35[25];
    char stringdata36[26];
    char stringdata37[26];
    char stringdata38[27];
    char stringdata39[21];
    char stringdata40[5];
    char stringdata41[23];
    char stringdata42[7];
    char stringdata43[22];
    char stringdata44[7];
    char stringdata45[27];
    char stringdata46[16];
    char stringdata47[6];
    char stringdata48[24];
    char stringdata49[23];
    char stringdata50[5];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_s21__Controller_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_s21__Controller_t qt_meta_stringdata_s21__Controller = {
    {
        QT_MOC_LITERAL(0, 15),  // "s21::Controller"
        QT_MOC_LITERAL(16, 19),  // "onOpenFileRequested"
        QT_MOC_LITERAL(36, 0),  // ""
        QT_MOC_LITERAL(37, 22),  // "onResetCameraRequested"
        QT_MOC_LITERAL(60, 22),  // "onRotationSpeedChanged"
        QT_MOC_LITERAL(83, 5),  // "value"
        QT_MOC_LITERAL(89, 24),  // "onBackgroundColorChanged"
        QT_MOC_LITERAL(114, 18),  // "onEdgeColorChanged"
        QT_MOC_LITERAL(133, 20),  // "onVertexColorChanged"
        QT_MOC_LITERAL(154, 22),  // "onEdgeThicknessChanged"
        QT_MOC_LITERAL(177, 19),  // "onVertexSizeChanged"
        QT_MOC_LITERAL(197, 18),  // "onWireframeToggled"
        QT_MOC_LITERAL(216, 17),  // "onLineTypeChanged"
        QT_MOC_LITERAL(234, 5),  // "index"
        QT_MOC_LITERAL(240, 21),  // "onRotationTimeUpdated"
        QT_MOC_LITERAL(262, 11),  // "timeSeconds"
        QT_MOC_LITERAL(274, 20),  // "onTransformRequested"
        QT_MOC_LITERAL(295, 12),  // "UserAction_t"
        QT_MOC_LITERAL(308, 6),  // "action"
        QT_MOC_LITERAL(315, 15),  // "onUndoRequested"
        QT_MOC_LITERAL(331, 15),  // "onRedoRequested"
        QT_MOC_LITERAL(347, 23),  // "onProjectionTypeChanged"
        QT_MOC_LITERAL(371, 14),  // "ProjectionType"
        QT_MOC_LITERAL(386, 4),  // "type"
        QT_MOC_LITERAL(391, 26),  // "onVertexDisplayTypeChanged"
        QT_MOC_LITERAL(418, 17),  // "VertexDisplayType"
        QT_MOC_LITERAL(436, 19),  // "onCameraViewChanged"
        QT_MOC_LITERAL(456, 8),  // "viewName"
        QT_MOC_LITERAL(465, 24),  // "onLightingEnabledChanged"
        QT_MOC_LITERAL(490, 7),  // "enabled"
        QT_MOC_LITERAL(498, 18),  // "onLightTypeChanged"
        QT_MOC_LITERAL(517, 21),  // "onLightAmbientChanged"
        QT_MOC_LITERAL(539, 21),  // "onLightDiffuseChanged"
        QT_MOC_LITERAL(561, 22),  // "onLightSpecularChanged"
        QT_MOC_LITERAL(584, 24),  // "onMaterialAmbientChanged"
        QT_MOC_LITERAL(609, 24),  // "onMaterialDiffuseChanged"
        QT_MOC_LITERAL(634, 25),  // "onMaterialSpecularChanged"
        QT_MOC_LITERAL(660, 25),  // "onMaterialEmissionChanged"
        QT_MOC_LITERAL(686, 26),  // "onMaterialShininessChanged"
        QT_MOC_LITERAL(713, 20),  // "onShowNormalsChanged"
        QT_MOC_LITERAL(734, 4),  // "show"
        QT_MOC_LITERAL(739, 22),  // "onSmoothNormalsChanged"
        QT_MOC_LITERAL(762, 6),  // "smooth"
        QT_MOC_LITERAL(769, 21),  // "onNormalLengthChanged"
        QT_MOC_LITERAL(791, 6),  // "length"
        QT_MOC_LITERAL(798, 26),  // "onTwoSidedRenderingChanged"
        QT_MOC_LITERAL(825, 15),  // "onCameraRotated"
        QT_MOC_LITERAL(841, 5),  // "delta"
        QT_MOC_LITERAL(847, 23),  // "onCameraDistanceChanged"
        QT_MOC_LITERAL(871, 22),  // "onLightPositionChanged"
        QT_MOC_LITERAL(894, 4)   // "axis"
    },
    "s21::Controller",
    "onOpenFileRequested",
    "",
    "onResetCameraRequested",
    "onRotationSpeedChanged",
    "value",
    "onBackgroundColorChanged",
    "onEdgeColorChanged",
    "onVertexColorChanged",
    "onEdgeThicknessChanged",
    "onVertexSizeChanged",
    "onWireframeToggled",
    "onLineTypeChanged",
    "index",
    "onRotationTimeUpdated",
    "timeSeconds",
    "onTransformRequested",
    "UserAction_t",
    "action",
    "onUndoRequested",
    "onRedoRequested",
    "onProjectionTypeChanged",
    "ProjectionType",
    "type",
    "onVertexDisplayTypeChanged",
    "VertexDisplayType",
    "onCameraViewChanged",
    "viewName",
    "onLightingEnabledChanged",
    "enabled",
    "onLightTypeChanged",
    "onLightAmbientChanged",
    "onLightDiffuseChanged",
    "onLightSpecularChanged",
    "onMaterialAmbientChanged",
    "onMaterialDiffuseChanged",
    "onMaterialSpecularChanged",
    "onMaterialEmissionChanged",
    "onMaterialShininessChanged",
    "onShowNormalsChanged",
    "show",
    "onSmoothNormalsChanged",
    "smooth",
    "onNormalLengthChanged",
    "length",
    "onTwoSidedRenderingChanged",
    "onCameraRotated",
    "delta",
    "onCameraDistanceChanged",
    "onLightPositionChanged",
    "axis"
};
#undef QT_MOC_LITERAL
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_s21__Controller[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
      34,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,  218,    2, 0x08,    1 /* Private */,
       3,    0,  219,    2, 0x08,    2 /* Private */,
       4,    1,  220,    2, 0x08,    3 /* Private */,
       6,    0,  223,    2, 0x08,    5 /* Private */,
       7,    0,  224,    2, 0x08,    6 /* Private */,
       8,    0,  225,    2, 0x08,    7 /* Private */,
       9,    1,  226,    2, 0x08,    8 /* Private */,
      10,    1,  229,    2, 0x08,   10 /* Private */,
      11,    0,  232,    2, 0x08,   12 /* Private */,
      12,    1,  233,    2, 0x08,   13 /* Private */,
      14,    1,  236,    2, 0x08,   15 /* Private */,
      16,    2,  239,    2, 0x08,   17 /* Private */,
      19,    0,  244,    2, 0x08,   20 /* Private */,
      20,    0,  245,    2, 0x08,   21 /* Private */,
      21,    1,  246,    2, 0x08,   22 /* Private */,
      24,    1,  249,    2, 0x08,   24 /* Private */,
      26,    1,  252,    2, 0x08,   26 /* Private */,
      28,    1,  255,    2, 0x08,   28 /* Private */,
      30,    1,  258,    2, 0x08,   30 /* Private */,
      31,    0,  261,    2, 0x08,   32 /* Private */,
      32,    0,  262,    2, 0x08,   33 /* Private */,
      33,    0,  263,    2, 0x08,   34 /* Private */,
      34,    0,  264,    2, 0x08,   35 /* Private */,
      35,    0,  265,    2, 0x08,   36 /* Private */,
      36,    0,  266,    2, 0x08,   37 /* Private */,
      37,    0,  267,    2, 0x08,   38 /* Private */,
      38,    1,  268,    2, 0x08,   39 /* Private */,
      39,    1,  271,    2, 0x08,   41 /* Private */,
      41,    1,  274,    2, 0x08,   43 /* Private */,
      43,    1,  277,    2, 0x08,   45 /* Private */,
      45,    1,  280,    2, 0x08,   47 /* Private */,
      46,    1,  283,    2, 0x08,   49 /* Private */,
      48,    1,  286,    2, 0x08,   51 /* Private */,
      49,    2,  289,    2, 0x08,   53 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,    5,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,    5,
    QMetaType::Void, QMetaType::Int,    5,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   13,
    QMetaType::Void, QMetaType::Float,   15,
    QMetaType::Void, 0x80000000 | 17, QMetaType::Float,   18,    5,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 22,   23,
    QMetaType::Void, 0x80000000 | 25,   23,
    QMetaType::Void, QMetaType::QString,   27,
    QMetaType::Void, QMetaType::Bool,   29,
    QMetaType::Void, QMetaType::Int,   23,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,    5,
    QMetaType::Void, QMetaType::Bool,   40,
    QMetaType::Void, QMetaType::Bool,   42,
    QMetaType::Void, QMetaType::Float,   44,
    QMetaType::Void, QMetaType::Bool,   29,
    QMetaType::Void, QMetaType::QVector3D,   47,
    QMetaType::Void, QMetaType::Float,   47,
    QMetaType::Void, QMetaType::QString, QMetaType::Float,   50,    5,

       0        // eod
};

Q_CONSTINIT const QMetaObject s21::Controller::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_s21__Controller.offsetsAndSizes,
    qt_meta_data_s21__Controller,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_s21__Controller_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<Controller, std::true_type>,
        // method 'onOpenFileRequested'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onResetCameraRequested'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onRotationSpeedChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'onBackgroundColorChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onEdgeColorChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onVertexColorChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onEdgeThicknessChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'onVertexSizeChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'onWireframeToggled'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onLineTypeChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'onRotationTimeUpdated'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<float, std::false_type>,
        // method 'onTransformRequested'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<UserAction_t, std::false_type>,
        QtPrivate::TypeAndForceComplete<float, std::false_type>,
        // method 'onUndoRequested'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onRedoRequested'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onProjectionTypeChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<ProjectionType, std::false_type>,
        // method 'onVertexDisplayTypeChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<VertexDisplayType, std::false_type>,
        // method 'onCameraViewChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'onLightingEnabledChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'onLightTypeChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'onLightAmbientChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onLightDiffuseChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onLightSpecularChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onMaterialAmbientChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onMaterialDiffuseChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onMaterialSpecularChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onMaterialEmissionChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onMaterialShininessChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'onShowNormalsChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'onSmoothNormalsChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'onNormalLengthChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<float, std::false_type>,
        // method 'onTwoSidedRenderingChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'onCameraRotated'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QVector3D &, std::false_type>,
        // method 'onCameraDistanceChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<float, std::false_type>,
        // method 'onLightPositionChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<float, std::false_type>
    >,
    nullptr
} };

void s21::Controller::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<Controller *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->onOpenFileRequested(); break;
        case 1: _t->onResetCameraRequested(); break;
        case 2: _t->onRotationSpeedChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 3: _t->onBackgroundColorChanged(); break;
        case 4: _t->onEdgeColorChanged(); break;
        case 5: _t->onVertexColorChanged(); break;
        case 6: _t->onEdgeThicknessChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 7: _t->onVertexSizeChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 8: _t->onWireframeToggled(); break;
        case 9: _t->onLineTypeChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 10: _t->onRotationTimeUpdated((*reinterpret_cast< std::add_pointer_t<float>>(_a[1]))); break;
        case 11: _t->onTransformRequested((*reinterpret_cast< std::add_pointer_t<UserAction_t>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<float>>(_a[2]))); break;
        case 12: _t->onUndoRequested(); break;
        case 13: _t->onRedoRequested(); break;
        case 14: _t->onProjectionTypeChanged((*reinterpret_cast< std::add_pointer_t<ProjectionType>>(_a[1]))); break;
        case 15: _t->onVertexDisplayTypeChanged((*reinterpret_cast< std::add_pointer_t<VertexDisplayType>>(_a[1]))); break;
        case 16: _t->onCameraViewChanged((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 17: _t->onLightingEnabledChanged((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 18: _t->onLightTypeChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 19: _t->onLightAmbientChanged(); break;
        case 20: _t->onLightDiffuseChanged(); break;
        case 21: _t->onLightSpecularChanged(); break;
        case 22: _t->onMaterialAmbientChanged(); break;
        case 23: _t->onMaterialDiffuseChanged(); break;
        case 24: _t->onMaterialSpecularChanged(); break;
        case 25: _t->onMaterialEmissionChanged(); break;
        case 26: _t->onMaterialShininessChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 27: _t->onShowNormalsChanged((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 28: _t->onSmoothNormalsChanged((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 29: _t->onNormalLengthChanged((*reinterpret_cast< std::add_pointer_t<float>>(_a[1]))); break;
        case 30: _t->onTwoSidedRenderingChanged((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 31: _t->onCameraRotated((*reinterpret_cast< std::add_pointer_t<QVector3D>>(_a[1]))); break;
        case 32: _t->onCameraDistanceChanged((*reinterpret_cast< std::add_pointer_t<float>>(_a[1]))); break;
        case 33: _t->onLightPositionChanged((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<float>>(_a[2]))); break;
        default: ;
        }
    }
}

const QMetaObject *s21::Controller::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *s21::Controller::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_s21__Controller.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int s21::Controller::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 34)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 34;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 34)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 34;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
