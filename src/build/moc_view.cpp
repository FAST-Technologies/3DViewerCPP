/****************************************************************************
** Meta object code from reading C++ file 'view.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.4.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../view/view.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'view.h' doesn't include <QObject>."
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
struct qt_meta_stringdata_s21__KeyboardHelpDialog_t {
    uint offsetsAndSizes[2];
    char stringdata0[24];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_s21__KeyboardHelpDialog_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_s21__KeyboardHelpDialog_t qt_meta_stringdata_s21__KeyboardHelpDialog = {
    {
        QT_MOC_LITERAL(0, 23)   // "s21::KeyboardHelpDialog"
    },
    "s21::KeyboardHelpDialog"
};
#undef QT_MOC_LITERAL
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_s21__KeyboardHelpDialog[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
       0,    0, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

       0        // eod
};

Q_CONSTINIT const QMetaObject s21::KeyboardHelpDialog::staticMetaObject = { {
    QMetaObject::SuperData::link<QDialog::staticMetaObject>(),
    qt_meta_stringdata_s21__KeyboardHelpDialog.offsetsAndSizes,
    qt_meta_data_s21__KeyboardHelpDialog,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_s21__KeyboardHelpDialog_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<KeyboardHelpDialog, std::true_type>
    >,
    nullptr
} };

void s21::KeyboardHelpDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    (void)_o;
    (void)_id;
    (void)_c;
    (void)_a;
}

const QMetaObject *s21::KeyboardHelpDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *s21::KeyboardHelpDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_s21__KeyboardHelpDialog.stringdata0))
        return static_cast<void*>(this);
    return QDialog::qt_metacast(_clname);
}

int s21::KeyboardHelpDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    return _id;
}
namespace {
struct qt_meta_stringdata_s21__View_t {
    uint offsetsAndSizes[114];
    char stringdata0[10];
    char stringdata1[18];
    char stringdata2[1];
    char stringdata3[21];
    char stringdata4[21];
    char stringdata5[6];
    char stringdata6[23];
    char stringdata7[17];
    char stringdata8[19];
    char stringdata9[21];
    char stringdata10[18];
    char stringdata11[16];
    char stringdata12[16];
    char stringdata13[6];
    char stringdata14[20];
    char stringdata15[12];
    char stringdata16[19];
    char stringdata17[13];
    char stringdata18[7];
    char stringdata19[14];
    char stringdata20[14];
    char stringdata21[22];
    char stringdata22[15];
    char stringdata23[5];
    char stringdata24[25];
    char stringdata25[18];
    char stringdata26[18];
    char stringdata27[9];
    char stringdata28[17];
    char stringdata29[7];
    char stringdata30[17];
    char stringdata31[23];
    char stringdata32[8];
    char stringdata33[17];
    char stringdata34[20];
    char stringdata35[20];
    char stringdata36[21];
    char stringdata37[23];
    char stringdata38[23];
    char stringdata39[24];
    char stringdata40[24];
    char stringdata41[25];
    char stringdata42[19];
    char stringdata43[5];
    char stringdata44[21];
    char stringdata45[7];
    char stringdata46[20];
    char stringdata47[7];
    char stringdata48[25];
    char stringdata49[14];
    char stringdata50[6];
    char stringdata51[22];
    char stringdata52[21];
    char stringdata53[5];
    char stringdata54[8];
    char stringdata55[17];
    char stringdata56[23];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_s21__View_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_s21__View_t qt_meta_stringdata_s21__View = {
    {
        QT_MOC_LITERAL(0, 9),  // "s21::View"
        QT_MOC_LITERAL(10, 17),  // "openFileRequested"
        QT_MOC_LITERAL(28, 0),  // ""
        QT_MOC_LITERAL(29, 20),  // "resetCameraRequested"
        QT_MOC_LITERAL(50, 20),  // "rotationSpeedChanged"
        QT_MOC_LITERAL(71, 5),  // "value"
        QT_MOC_LITERAL(77, 22),  // "backgroundColorChanged"
        QT_MOC_LITERAL(100, 16),  // "edgeColorChanged"
        QT_MOC_LITERAL(117, 18),  // "vertexColorChanged"
        QT_MOC_LITERAL(136, 20),  // "edgeThicknessChanged"
        QT_MOC_LITERAL(157, 17),  // "vertexSizeChanged"
        QT_MOC_LITERAL(175, 15),  // "toggleWireframe"
        QT_MOC_LITERAL(191, 15),  // "lineTypeChanged"
        QT_MOC_LITERAL(207, 5),  // "index"
        QT_MOC_LITERAL(213, 19),  // "rotationTimeUpdated"
        QT_MOC_LITERAL(233, 11),  // "timeSeconds"
        QT_MOC_LITERAL(245, 18),  // "transformRequested"
        QT_MOC_LITERAL(264, 12),  // "UserAction_t"
        QT_MOC_LITERAL(277, 6),  // "action"
        QT_MOC_LITERAL(284, 13),  // "undoRequested"
        QT_MOC_LITERAL(298, 13),  // "redoRequested"
        QT_MOC_LITERAL(312, 21),  // "projectionTypeChanged"
        QT_MOC_LITERAL(334, 14),  // "ProjectionType"
        QT_MOC_LITERAL(349, 4),  // "type"
        QT_MOC_LITERAL(354, 24),  // "vertexDisplayTypeChanged"
        QT_MOC_LITERAL(379, 17),  // "VertexDisplayType"
        QT_MOC_LITERAL(397, 17),  // "cameraViewChanged"
        QT_MOC_LITERAL(415, 8),  // "viewName"
        QT_MOC_LITERAL(424, 16),  // "takeImageRequest"
        QT_MOC_LITERAL(441, 6),  // "format"
        QT_MOC_LITERAL(448, 16),  // "recordGifRequest"
        QT_MOC_LITERAL(465, 22),  // "lightingEnabledChanged"
        QT_MOC_LITERAL(488, 7),  // "enabled"
        QT_MOC_LITERAL(496, 16),  // "lightTypeChanged"
        QT_MOC_LITERAL(513, 19),  // "lightAmbientChanged"
        QT_MOC_LITERAL(533, 19),  // "lightDiffuseChanged"
        QT_MOC_LITERAL(553, 20),  // "lightSpecularChanged"
        QT_MOC_LITERAL(574, 22),  // "materialAmbientChanged"
        QT_MOC_LITERAL(597, 22),  // "materialDiffuseChanged"
        QT_MOC_LITERAL(620, 23),  // "materialSpecularChanged"
        QT_MOC_LITERAL(644, 23),  // "materialEmissionChanged"
        QT_MOC_LITERAL(668, 24),  // "materialShininessChanged"
        QT_MOC_LITERAL(693, 18),  // "showNormalsChanged"
        QT_MOC_LITERAL(712, 4),  // "show"
        QT_MOC_LITERAL(717, 20),  // "smoothNormalsChanged"
        QT_MOC_LITERAL(738, 6),  // "smooth"
        QT_MOC_LITERAL(745, 19),  // "normalLengthChanged"
        QT_MOC_LITERAL(765, 6),  // "length"
        QT_MOC_LITERAL(772, 24),  // "twoSidedRenderingChanged"
        QT_MOC_LITERAL(797, 13),  // "cameraRotated"
        QT_MOC_LITERAL(811, 5),  // "delta"
        QT_MOC_LITERAL(817, 21),  // "cameraDistanceChanged"
        QT_MOC_LITERAL(839, 20),  // "lightPositionChanged"
        QT_MOC_LITERAL(860, 4),  // "axis"
        QT_MOC_LITERAL(865, 7),  // "setupUI"
        QT_MOC_LITERAL(873, 16),  // "showKeyboardHelp"
        QT_MOC_LITERAL(890, 22)   // "setupKeyboardShortcuts"
    },
    "s21::View",
    "openFileRequested",
    "",
    "resetCameraRequested",
    "rotationSpeedChanged",
    "value",
    "backgroundColorChanged",
    "edgeColorChanged",
    "vertexColorChanged",
    "edgeThicknessChanged",
    "vertexSizeChanged",
    "toggleWireframe",
    "lineTypeChanged",
    "index",
    "rotationTimeUpdated",
    "timeSeconds",
    "transformRequested",
    "UserAction_t",
    "action",
    "undoRequested",
    "redoRequested",
    "projectionTypeChanged",
    "ProjectionType",
    "type",
    "vertexDisplayTypeChanged",
    "VertexDisplayType",
    "cameraViewChanged",
    "viewName",
    "takeImageRequest",
    "format",
    "recordGifRequest",
    "lightingEnabledChanged",
    "enabled",
    "lightTypeChanged",
    "lightAmbientChanged",
    "lightDiffuseChanged",
    "lightSpecularChanged",
    "materialAmbientChanged",
    "materialDiffuseChanged",
    "materialSpecularChanged",
    "materialEmissionChanged",
    "materialShininessChanged",
    "showNormalsChanged",
    "show",
    "smoothNormalsChanged",
    "smooth",
    "normalLengthChanged",
    "length",
    "twoSidedRenderingChanged",
    "cameraRotated",
    "delta",
    "cameraDistanceChanged",
    "lightPositionChanged",
    "axis",
    "setupUI",
    "showKeyboardHelp",
    "setupKeyboardShortcuts"
};
#undef QT_MOC_LITERAL
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_s21__View[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
      40,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
      37,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,  254,    2, 0x06,    1 /* Public */,
       3,    0,  255,    2, 0x06,    2 /* Public */,
       4,    1,  256,    2, 0x06,    3 /* Public */,
       6,    0,  259,    2, 0x06,    5 /* Public */,
       7,    0,  260,    2, 0x06,    6 /* Public */,
       8,    0,  261,    2, 0x06,    7 /* Public */,
       9,    1,  262,    2, 0x06,    8 /* Public */,
      10,    1,  265,    2, 0x06,   10 /* Public */,
      11,    0,  268,    2, 0x06,   12 /* Public */,
      12,    1,  269,    2, 0x06,   13 /* Public */,
      14,    1,  272,    2, 0x06,   15 /* Public */,
      16,    2,  275,    2, 0x06,   17 /* Public */,
      16,    1,  280,    2, 0x26,   20 /* Public | MethodCloned */,
      19,    0,  283,    2, 0x06,   22 /* Public */,
      20,    0,  284,    2, 0x06,   23 /* Public */,
      21,    1,  285,    2, 0x06,   24 /* Public */,
      24,    1,  288,    2, 0x06,   26 /* Public */,
      26,    1,  291,    2, 0x06,   28 /* Public */,
      28,    1,  294,    2, 0x06,   30 /* Public */,
      30,    0,  297,    2, 0x06,   32 /* Public */,
      31,    1,  298,    2, 0x06,   33 /* Public */,
      33,    1,  301,    2, 0x06,   35 /* Public */,
      34,    0,  304,    2, 0x06,   37 /* Public */,
      35,    0,  305,    2, 0x06,   38 /* Public */,
      36,    0,  306,    2, 0x06,   39 /* Public */,
      37,    0,  307,    2, 0x06,   40 /* Public */,
      38,    0,  308,    2, 0x06,   41 /* Public */,
      39,    0,  309,    2, 0x06,   42 /* Public */,
      40,    0,  310,    2, 0x06,   43 /* Public */,
      41,    1,  311,    2, 0x06,   44 /* Public */,
      42,    1,  314,    2, 0x06,   46 /* Public */,
      44,    1,  317,    2, 0x06,   48 /* Public */,
      46,    1,  320,    2, 0x06,   50 /* Public */,
      48,    1,  323,    2, 0x06,   52 /* Public */,
      49,    1,  326,    2, 0x06,   54 /* Public */,
      51,    1,  329,    2, 0x06,   56 /* Public */,
      52,    2,  332,    2, 0x06,   58 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
      54,    0,  337,    2, 0x08,   61 /* Private */,
      55,    0,  338,    2, 0x08,   62 /* Private */,
      56,    0,  339,    2, 0x08,   63 /* Private */,

 // signals: parameters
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
    QMetaType::Void, 0x80000000 | 17,   18,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 22,   23,
    QMetaType::Void, 0x80000000 | 25,   23,
    QMetaType::Void, QMetaType::QString,   27,
    QMetaType::Void, QMetaType::QString,   29,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Bool,   32,
    QMetaType::Void, QMetaType::Int,   23,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,    5,
    QMetaType::Void, QMetaType::Bool,   43,
    QMetaType::Void, QMetaType::Bool,   45,
    QMetaType::Void, QMetaType::Float,   47,
    QMetaType::Void, QMetaType::Bool,   32,
    QMetaType::Void, QMetaType::QVector3D,   50,
    QMetaType::Void, QMetaType::Float,   50,
    QMetaType::Void, QMetaType::QString, QMetaType::Float,   53,    5,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

Q_CONSTINIT const QMetaObject s21::View::staticMetaObject = { {
    QMetaObject::SuperData::link<QMainWindow::staticMetaObject>(),
    qt_meta_stringdata_s21__View.offsetsAndSizes,
    qt_meta_data_s21__View,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_s21__View_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<View, std::true_type>,
        // method 'openFileRequested'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'resetCameraRequested'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'rotationSpeedChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'backgroundColorChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'edgeColorChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'vertexColorChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'edgeThicknessChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'vertexSizeChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'toggleWireframe'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'lineTypeChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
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
        // method 'undoRequested'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'redoRequested'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'projectionTypeChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<ProjectionType, std::false_type>,
        // method 'vertexDisplayTypeChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<VertexDisplayType, std::false_type>,
        // method 'cameraViewChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'takeImageRequest'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'recordGifRequest'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'lightingEnabledChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'lightTypeChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'lightAmbientChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'lightDiffuseChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'lightSpecularChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'materialAmbientChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'materialDiffuseChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'materialSpecularChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'materialEmissionChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'materialShininessChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'showNormalsChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'smoothNormalsChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'normalLengthChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<float, std::false_type>,
        // method 'twoSidedRenderingChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'cameraRotated'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QVector3D &, std::false_type>,
        // method 'cameraDistanceChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<float, std::false_type>,
        // method 'lightPositionChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<float, std::false_type>,
        // method 'setupUI'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'showKeyboardHelp'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'setupKeyboardShortcuts'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void s21::View::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<View *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->openFileRequested(); break;
        case 1: _t->resetCameraRequested(); break;
        case 2: _t->rotationSpeedChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 3: _t->backgroundColorChanged(); break;
        case 4: _t->edgeColorChanged(); break;
        case 5: _t->vertexColorChanged(); break;
        case 6: _t->edgeThicknessChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 7: _t->vertexSizeChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 8: _t->toggleWireframe(); break;
        case 9: _t->lineTypeChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 10: _t->rotationTimeUpdated((*reinterpret_cast< std::add_pointer_t<float>>(_a[1]))); break;
        case 11: _t->transformRequested((*reinterpret_cast< std::add_pointer_t<UserAction_t>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<float>>(_a[2]))); break;
        case 12: _t->transformRequested((*reinterpret_cast< std::add_pointer_t<UserAction_t>>(_a[1]))); break;
        case 13: _t->undoRequested(); break;
        case 14: _t->redoRequested(); break;
        case 15: _t->projectionTypeChanged((*reinterpret_cast< std::add_pointer_t<ProjectionType>>(_a[1]))); break;
        case 16: _t->vertexDisplayTypeChanged((*reinterpret_cast< std::add_pointer_t<VertexDisplayType>>(_a[1]))); break;
        case 17: _t->cameraViewChanged((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 18: _t->takeImageRequest((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 19: _t->recordGifRequest(); break;
        case 20: _t->lightingEnabledChanged((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 21: _t->lightTypeChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 22: _t->lightAmbientChanged(); break;
        case 23: _t->lightDiffuseChanged(); break;
        case 24: _t->lightSpecularChanged(); break;
        case 25: _t->materialAmbientChanged(); break;
        case 26: _t->materialDiffuseChanged(); break;
        case 27: _t->materialSpecularChanged(); break;
        case 28: _t->materialEmissionChanged(); break;
        case 29: _t->materialShininessChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 30: _t->showNormalsChanged((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 31: _t->smoothNormalsChanged((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 32: _t->normalLengthChanged((*reinterpret_cast< std::add_pointer_t<float>>(_a[1]))); break;
        case 33: _t->twoSidedRenderingChanged((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 34: _t->cameraRotated((*reinterpret_cast< std::add_pointer_t<QVector3D>>(_a[1]))); break;
        case 35: _t->cameraDistanceChanged((*reinterpret_cast< std::add_pointer_t<float>>(_a[1]))); break;
        case 36: _t->lightPositionChanged((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<float>>(_a[2]))); break;
        case 37: _t->setupUI(); break;
        case 38: _t->showKeyboardHelp(); break;
        case 39: _t->setupKeyboardShortcuts(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (View::*)();
            if (_t _q_method = &View::openFileRequested; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (View::*)();
            if (_t _q_method = &View::resetCameraRequested; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (View::*)(int );
            if (_t _q_method = &View::rotationSpeedChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (View::*)();
            if (_t _q_method = &View::backgroundColorChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (View::*)();
            if (_t _q_method = &View::edgeColorChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (View::*)();
            if (_t _q_method = &View::vertexColorChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (View::*)(int );
            if (_t _q_method = &View::edgeThicknessChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 6;
                return;
            }
        }
        {
            using _t = void (View::*)(int );
            if (_t _q_method = &View::vertexSizeChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 7;
                return;
            }
        }
        {
            using _t = void (View::*)();
            if (_t _q_method = &View::toggleWireframe; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 8;
                return;
            }
        }
        {
            using _t = void (View::*)(int );
            if (_t _q_method = &View::lineTypeChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 9;
                return;
            }
        }
        {
            using _t = void (View::*)(float );
            if (_t _q_method = &View::rotationTimeUpdated; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 10;
                return;
            }
        }
        {
            using _t = void (View::*)(UserAction_t , float );
            if (_t _q_method = &View::transformRequested; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 11;
                return;
            }
        }
        {
            using _t = void (View::*)();
            if (_t _q_method = &View::undoRequested; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 13;
                return;
            }
        }
        {
            using _t = void (View::*)();
            if (_t _q_method = &View::redoRequested; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 14;
                return;
            }
        }
        {
            using _t = void (View::*)(ProjectionType );
            if (_t _q_method = &View::projectionTypeChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 15;
                return;
            }
        }
        {
            using _t = void (View::*)(VertexDisplayType );
            if (_t _q_method = &View::vertexDisplayTypeChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 16;
                return;
            }
        }
        {
            using _t = void (View::*)(const QString & );
            if (_t _q_method = &View::cameraViewChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 17;
                return;
            }
        }
        {
            using _t = void (View::*)(const QString & );
            if (_t _q_method = &View::takeImageRequest; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 18;
                return;
            }
        }
        {
            using _t = void (View::*)();
            if (_t _q_method = &View::recordGifRequest; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 19;
                return;
            }
        }
        {
            using _t = void (View::*)(bool );
            if (_t _q_method = &View::lightingEnabledChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 20;
                return;
            }
        }
        {
            using _t = void (View::*)(int );
            if (_t _q_method = &View::lightTypeChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 21;
                return;
            }
        }
        {
            using _t = void (View::*)();
            if (_t _q_method = &View::lightAmbientChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 22;
                return;
            }
        }
        {
            using _t = void (View::*)();
            if (_t _q_method = &View::lightDiffuseChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 23;
                return;
            }
        }
        {
            using _t = void (View::*)();
            if (_t _q_method = &View::lightSpecularChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 24;
                return;
            }
        }
        {
            using _t = void (View::*)();
            if (_t _q_method = &View::materialAmbientChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 25;
                return;
            }
        }
        {
            using _t = void (View::*)();
            if (_t _q_method = &View::materialDiffuseChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 26;
                return;
            }
        }
        {
            using _t = void (View::*)();
            if (_t _q_method = &View::materialSpecularChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 27;
                return;
            }
        }
        {
            using _t = void (View::*)();
            if (_t _q_method = &View::materialEmissionChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 28;
                return;
            }
        }
        {
            using _t = void (View::*)(int );
            if (_t _q_method = &View::materialShininessChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 29;
                return;
            }
        }
        {
            using _t = void (View::*)(bool );
            if (_t _q_method = &View::showNormalsChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 30;
                return;
            }
        }
        {
            using _t = void (View::*)(bool );
            if (_t _q_method = &View::smoothNormalsChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 31;
                return;
            }
        }
        {
            using _t = void (View::*)(float );
            if (_t _q_method = &View::normalLengthChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 32;
                return;
            }
        }
        {
            using _t = void (View::*)(bool );
            if (_t _q_method = &View::twoSidedRenderingChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 33;
                return;
            }
        }
        {
            using _t = void (View::*)(const QVector3D & );
            if (_t _q_method = &View::cameraRotated; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 34;
                return;
            }
        }
        {
            using _t = void (View::*)(float );
            if (_t _q_method = &View::cameraDistanceChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 35;
                return;
            }
        }
        {
            using _t = void (View::*)(const QString & , float );
            if (_t _q_method = &View::lightPositionChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 36;
                return;
            }
        }
    }
}

const QMetaObject *s21::View::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *s21::View::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_s21__View.stringdata0))
        return static_cast<void*>(this);
    return QMainWindow::qt_metacast(_clname);
}

int s21::View::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 40)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 40;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 40)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 40;
    }
    return _id;
}

// SIGNAL 0
void s21::View::openFileRequested()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void s21::View::resetCameraRequested()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void s21::View::rotationSpeedChanged(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void s21::View::backgroundColorChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void s21::View::edgeColorChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void s21::View::vertexColorChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}

// SIGNAL 6
void s21::View::edgeThicknessChanged(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}

// SIGNAL 7
void s21::View::vertexSizeChanged(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 7, _a);
}

// SIGNAL 8
void s21::View::toggleWireframe()
{
    QMetaObject::activate(this, &staticMetaObject, 8, nullptr);
}

// SIGNAL 9
void s21::View::lineTypeChanged(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 9, _a);
}

// SIGNAL 10
void s21::View::rotationTimeUpdated(float _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 10, _a);
}

// SIGNAL 11
void s21::View::transformRequested(UserAction_t _t1, float _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 11, _a);
}

// SIGNAL 13
void s21::View::undoRequested()
{
    QMetaObject::activate(this, &staticMetaObject, 13, nullptr);
}

// SIGNAL 14
void s21::View::redoRequested()
{
    QMetaObject::activate(this, &staticMetaObject, 14, nullptr);
}

// SIGNAL 15
void s21::View::projectionTypeChanged(ProjectionType _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 15, _a);
}

// SIGNAL 16
void s21::View::vertexDisplayTypeChanged(VertexDisplayType _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 16, _a);
}

// SIGNAL 17
void s21::View::cameraViewChanged(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 17, _a);
}

// SIGNAL 18
void s21::View::takeImageRequest(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 18, _a);
}

// SIGNAL 19
void s21::View::recordGifRequest()
{
    QMetaObject::activate(this, &staticMetaObject, 19, nullptr);
}

// SIGNAL 20
void s21::View::lightingEnabledChanged(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 20, _a);
}

// SIGNAL 21
void s21::View::lightTypeChanged(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 21, _a);
}

// SIGNAL 22
void s21::View::lightAmbientChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 22, nullptr);
}

// SIGNAL 23
void s21::View::lightDiffuseChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 23, nullptr);
}

// SIGNAL 24
void s21::View::lightSpecularChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 24, nullptr);
}

// SIGNAL 25
void s21::View::materialAmbientChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 25, nullptr);
}

// SIGNAL 26
void s21::View::materialDiffuseChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 26, nullptr);
}

// SIGNAL 27
void s21::View::materialSpecularChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 27, nullptr);
}

// SIGNAL 28
void s21::View::materialEmissionChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 28, nullptr);
}

// SIGNAL 29
void s21::View::materialShininessChanged(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 29, _a);
}

// SIGNAL 30
void s21::View::showNormalsChanged(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 30, _a);
}

// SIGNAL 31
void s21::View::smoothNormalsChanged(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 31, _a);
}

// SIGNAL 32
void s21::View::normalLengthChanged(float _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 32, _a);
}

// SIGNAL 33
void s21::View::twoSidedRenderingChanged(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 33, _a);
}

// SIGNAL 34
void s21::View::cameraRotated(const QVector3D & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 34, _a);
}

// SIGNAL 35
void s21::View::cameraDistanceChanged(float _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 35, _a);
}

// SIGNAL 36
void s21::View::lightPositionChanged(const QString & _t1, float _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 36, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
