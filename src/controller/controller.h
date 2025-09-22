#ifndef CPP4_3DVIEWER_V2_0_CONTROLLER_CONTROLLER_H_
#define CPP4_3DVIEWER_V2_0_CONTROLLER_CONTROLLER_H_

/// \file
/// \brief Контроллер связывает View и Facade: обрабатывает сигналы UI,
///        вызывает действия фасада и обновляет представление.

#include <QDebug>
#include <QObject>
#include <QString>

#include "../constant_types.h"
#include "../view/view.h"

namespace s21 {

class Facade;  // вперёд, чтобы не тянуть заголовок в .h

/// \brief Qt-контроллер, координирующий View и бизнес-логику (Facade).
class Controller : public QObject {
  Q_OBJECT

 public:
  /// \brief Создать контроллер и подключить сигналы View.
  explicit Controller(View* view, QObject* parent = nullptr);

  /// \brief Виртуальный деструктор.
  ~Controller() override;

 private slots:
  /// \brief Открыть OBJ-файл через диалог.
  void onOpenFileRequested();

  /// \brief Сбросить камеру.
  void onResetCameraRequested();

  /// \brief Изменить скорость вращения (слайдер UI).
  void onRotationSpeedChanged(int value);

  /// \brief Выбрать цвет фона.
  void onBackgroundColorChanged();

  /// \brief Выбрать цвет рёбер.
  void onEdgeColorChanged();

  /// \brief Выбрать цвет вершин.
  void onVertexColorChanged();

  /// \brief Изменить толщину рёбер.
  void onEdgeThicknessChanged(int value);

  /// \brief Изменить размер вершин.
  void onVertexSizeChanged(int value);

  /// \brief Включить/выключить каркас.
  void onWireframeToggled();

  /// \brief Изменить тип линии (сплошные/пунктир/штрихпунктир).
  void onLineTypeChanged(int index);

  /// \brief Обновить отображаемое время вращения.
  void onRotationTimeUpdated(float timeSeconds);

  /// \brief Применить трансформацию (перемещение/поворот/масштаб).
  void onTransformRequested(UserAction_t action, float value);

  /// \brief Отмена последнего действия.
  void onUndoRequested();

  /// \brief Повтор отменённого действия.
  void onRedoRequested();

  /// \brief Сменить тип проекции.
  void onProjectionTypeChanged(ProjectionType type);

  /// \brief Сменить отображение вершин.
  void onVertexDisplayTypeChanged(VertexDisplayType type);

  /// \brief Сменить преднастроенный вид камеры.
  void onCameraViewChanged(const QString& viewName);

  /// \brief Включить возможность использования освещения.
  void onLightingEnabledChanged(bool enabled);

  /// \brief Сменить тип освещения.
  void onLightTypeChanged(int type);

  /// \brief Выбрать тип освещения Ambient.
  void onLightAmbientChanged();

  /// \brief Выбрать тип освещения Diffuse.
  void onLightDiffuseChanged();

  /// \brief Выбрать тип освещения Specular.
  void onLightSpecularChanged();

  /// \brief Сменить тип освещения для материала.
  void onMaterialAmbientChanged();

  /// \brief Выбрать тип освещения материала Diffuse.
  void onMaterialDiffuseChanged();

  /// \brief Выбрать тип освещения материала Specular.
  void onMaterialSpecularChanged();

  /// \brief Выбрать тип освещения материала Emission.
  void onMaterialEmissionChanged();

  /// \brief Выбрать тип освещения материала Shininess.
  void onMaterialShininessChanged(int value);

  /// \brief Сменить режим показа нормалей.
  void onShowNormalsChanged(bool show);

  /// \brief Включить режим сглаживания нормалей.
  void onSmoothNormalsChanged(bool smooth);

  /// \brief Изменить длину отображаемых нормалей.
  void onNormalLengthChanged(float length);

  /// \brief Включить возможность двухстороннего рендера модели.
  void onTwoSidedRenderingChanged(bool enabled);

  /// \brief Обработать вращение камеры (из GLWidget).
  void onCameraRotated(const QVector3D& delta);

  /// \brief Обработать изменение дистанции камеры (из GLWidget).
  void onCameraDistanceChanged(float delta);

  /// \brief Обработать изменение позиции света.
  void onLightPositionChanged(const QString& axis, float value);

 private:
  View* view;  ///< Активное представление (UI).
  Facade& facade;  ///< Ссылка на фасад (бизнес-логика, синглтон).

  float lastLightPosX = 2.0f;
  float lastLightPosY = 4.0f;
  float lastLightPosZ = 2.0f;

  /// \brief Обновить строку статуса по данным модели.
  void updateModelInfo();

  /// \brief Обновить доступность/состояние элементов управления.
  void updateControlsState();
};

}  // namespace s21

#endif  // CPP4_3DVIEWER_V2_0_CONTROLLER_CONTROLLER_H_
