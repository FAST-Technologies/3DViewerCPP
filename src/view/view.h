#ifndef CPP4_3DVIEWER_V2_0_VIEW_VIEW_H_
#define CPP4_3DVIEWER_V2_0_VIEW_VIEW_H_

/// \file
/// \brief Главное окно приложения и панель управления 3D-просмотрщиком.

#include <QCheckBox>
#include <QColorDialog>
#include <QDebug>
#include <QDoubleSpinBox>
#include <QKeyEvent>
#include <QMainWindow>
#include <QString>
#include <QTimer>
#include <QDialog>
#include <QTabWidget>

#include "../constant_types.h"

class QLabel;
class QSlider;
class QPushButton;
class QComboBox;
class QProgressBar;
class QScrollArea;
class QTabWidget;
class QLineEdit;

#include "../glwidget/glwidget.h"
#include "../objloader/objloader.h"
#include "../settings_store/settings_store.h"

namespace s21 {

class GLWidget;

enum class ProjectionType : int;
enum class VertexDisplayType : int;

#ifndef slots
#define slots Q_SLOTS
#endif

/**
 * \brief Побочное окно с интсрукциями по эксплуатации приложения.
 */
class KeyboardHelpDialog : public QDialog {
  Q_OBJECT
public:
  explicit KeyboardHelpDialog(QWidget* parent = nullptr);
};

/**
 * \brief Класс представления (View): главное окно + панель управления.
 *
 * Отвечает за создание и компоновку UI, маршрутизацию событий (сигналы),
 * а также синхронизацию состояния контролов с \ref GLWidget.
 *
 * \sa GLWidget, SettingsStore
 */
class View : public QMainWindow {
  Q_OBJECT

 public:
  /// \brief Создать окно.
  explicit View(QWidget* parent = nullptr);

  /// \brief Виртуальный деструктор.
  ~View() override;

  /// \brief Доступ к OpenGL-виджету.
  GLWidget* getGLWidget() const;

  /// \brief Кнопка Undo (для контроллера).
  QPushButton* getUndoButton() const { return undoButton; }

  /// \brief Кнопка Redo (для контроллера).
  QPushButton* getRedoButton() const { return redoButton; }

  /// \brief Установить текст строки состояния.
  void setStatus(const QString& text);

  /// \brief Обновить доступность контролов исходя из состояния модели.
  void updateControlsState();

  /// \brief Обновить подпись кнопки «Каркас/Сплошная».
  void setWireframeButtonText(const QString& text);

  /// \brief Обновить метку «Время вращения».
  void setRotationTimeLabelText(const QString& text);

  /// \name Индикация прогресса записи GIF
  ///@{
  /// \brief Статус загрузки GIF изображения.
  void showGifProgress(int maxValue);

  /// \brief Обновление статуса загрузки GIF изображения.
  void updateGifProgress(int value);

  /// \brief Статус завершения загрузки GIF изображения.
  void finishGifProgress();
  ///@}

  /// \brief Сбросить настройки UI к значениям по умолчанию (и сохранить).
  void resetAllSettings();

  /// \brief Обновить текст кнопки осей координат.
  void setAxesButtonText(bool on);

 signals:
  /// \name Сигналы пользовательских действий
  ///@{
  /// \brief Сигнал обновления открытия файла.
  void openFileRequested();

  /// \brief Сигнал сброса камеры.
  void resetCameraRequested();

  /// \brief Сигнал обновления скорости вращения.
  void rotationSpeedChanged(int value);

  /// \brief Сигнал обновления заднего фона.
  void backgroundColorChanged();

  /// \brief Сигнал обновления цвета ребра.
  void edgeColorChanged();

  /// \brief Сигнал обновления цвета вершины.
  void vertexColorChanged();

  /// \brief Сигнал обновления толщины ребра.
  void edgeThicknessChanged(int value);

  /// \brief Сигнал обновления размера вершины.
  void vertexSizeChanged(int value);

  /// \brief Сигнал изменения режима отображения модели.
  void toggleWireframe();

  /// \brief Сигнал обновления типа линии.
  void lineTypeChanged(int index);

  /// \note Этот сигнал не используется напрямую в текущей связке
  ///       (контроллер слушает GLWidget). Сохранён для совместимости.
  void rotationTimeUpdated(float timeSeconds);

  /// \brief Сигнал обновления типа трансформации.
  void transformRequested(UserAction_t action, float value = 0.0f);

  /// \brief Сигнал возрата предыдущей трансформации.
  void undoRequested();

  /// \brief Сигнал возрата следующей трансформации.
  void redoRequested();

  /// \brief Сигнал изменения типа проекции.
  void projectionTypeChanged(ProjectionType type);

  /// \brief Сигнал отображения вида отображения вершины.
  void vertexDisplayTypeChanged(VertexDisplayType type);

  /// \brief Сигнал изменения вида с камеры.
  void cameraViewChanged(const QString& viewName);

  /// \brief Запрос сохранить изображение в формате \p format.
  void takeImageRequest(const QString& format);

  /// \brief Запрос начать запись GIF.
  void recordGifRequest();
  ///@}

  /// \brief Сигнал о включении освещения.
  void lightingEnabledChanged(bool enabled);

  /// \brief Сигнал изменения типа освещения.
  void lightTypeChanged(int type);

  /// \brief Сигнал изменения типа освещения на Ambient.
  void lightAmbientChanged();

  /// \brief Сигнал изменения типа освещения на Diffuse.
  void lightDiffuseChanged();

  /// \brief Сигнал изменения типа освещения на Specular.
  void lightSpecularChanged();

  /// \brief Сигнал изменения типа освещения материала на Ambient.
  void materialAmbientChanged();

  /// \brief Сигнал изменения типа освещения материала на Diffuse.
  void materialDiffuseChanged();

  /// \brief Сигнал изменения типа освещения материала на Specular.
  void materialSpecularChanged();

  /// \brief Сигнал изменения типа освещения материала на Emission.
  void materialEmissionChanged();

  /// \brief Сигнал изменения величины блеска shininess.
  void materialShininessChanged(int value);

  /// \brief Сигнал о включении флага отображения нормали.
  void showNormalsChanged(bool show);

  /// \brief Сигнал об изменении сглаживания нормали.
  void smoothNormalsChanged(bool smooth);

  /// \brief Сигнал об изменении длины нормали.
  void normalLengthChanged(float length);

  /// \brief Сигнал о двухстороннем рендеринге 3D-объекта.
  void twoSidedRenderingChanged(bool enabled);

  /// \brief Сигнал вращения камеры.
  void cameraRotated(const QVector3D& delta);

  /// \brief Сигнал изменения расстояния камеры.
  void cameraDistanceChanged(float delta);

  /// \brief Сигнал изменения расстояния освещения.
  void lightPositionChanged(const QString& axis, float value);

 private:
  int currentProjectionIndex = 0;  ///< Тип проекции по умолчанию.
  int currentVertexDisplayIndex = 0;  ///< Тип отображения вершины по умолчанию.
  int currentLineTypeIndex = 0;  ///< Тип выбранной линии по умолчанию.
  int currentLightTypeIndex = 0;  ///< Тип выбранного освешения.

  bool edgeModeActive = false;  ///< Флаг для режима увеличения толщины рёбер.
  QTimer* edgeModeTimer = nullptr;  ///< Таймер для сброса состояния.
  bool vertexModeActive =
      false;  ///< Флаг для режима увеличения размера вершин.
  QTimer* vertexModeTimer = nullptr;  ///< Таймер для сброса состояния.
  bool shininessModeActive =
      false;  ///< Флаг для режима увеличения значения блестка.
  QTimer* shininessModeTimer = nullptr;  ///< Таймер для сброса состояния.
  bool normalsModeActive = false;  ///< Флаг для режима включения нормалей.
  QTimer* normalsModeTimer = nullptr;  ///<  Таймер для сброса состояния.

  // Состояния для комбинированных клавиш
  bool xModeActive = false;
  bool yModeActive = false;
  bool zModeActive = false;
  QTimer* xModeTimer = nullptr;
  QTimer* yModeTimer = nullptr;
  QTimer* zModeTimer = nullptr;

  /// OpenGL-виджет для визуализации модели.
  GLWidget* glWidget = nullptr;
  LightingSystem* lightingSystem = nullptr;

  // Метки/подписи:
  QLabel* speedTitle = nullptr;
  QLabel* edgeThicknessTitle = nullptr;
  QLabel* vertexSizeTitle = nullptr;
  QLabel* statusLabel = nullptr;
  QLabel* speedLabel = nullptr;
  QLabel* rotationTimeLabel = nullptr;
  QLabel* edgeThicknessLabel = nullptr;
  QLabel* vertexSizeLabel = nullptr;
  QLabel* lineTypeLabel = nullptr;
  QLabel* projectionLabel = nullptr;
  QLabel* vertexDisplayLabel = nullptr;
  QLabel* gifStatusLabel_ = nullptr;
  QLabel* lightTypeLabel = nullptr;
  QLabel* lightPosLabel = nullptr;
  QLabel* shininessLabel = nullptr;
  QLabel* shininessValueLabel = nullptr;
  QLabel* normalLengthLabel = nullptr;
  QLabel* materialColorLabel = nullptr;
  QLabel* lightColorLabel = nullptr;
  QLabel* normalLengthValueLabel = nullptr;

  // Слайдеры:
  QSlider* rotationSpeedSlider = nullptr;
  QSlider* edgeThicknessSlider = nullptr;
  QSlider* vertexSizeSlider = nullptr;
  QSlider* shininessSlider = nullptr;
  QSlider* normalLengthSlider = nullptr;

  // Комбобоксы:
  QComboBox* lineTypeCombo = nullptr;
  QComboBox* projectionCombo = nullptr;
  QComboBox* vertexDisplayCombo = nullptr;
  QComboBox* lightTypeCombo = nullptr;

  // Чекбоксы
  QCheckBox* lightingEnabledCheck = nullptr;
  QCheckBox* showNormalsCheck = nullptr;
  QCheckBox* smoothNormalsCheck = nullptr;
  QCheckBox* twoSidedRenderingCheck = nullptr;

  // Кнопки верхней панели:
  QPushButton* openButton = nullptr;
  QPushButton* resetButton = nullptr;
  QPushButton* colorButton = nullptr;
  QPushButton* edgeColorButton = nullptr;
  QPushButton* vertexColorButton = nullptr;
  QPushButton* wireframeButton = nullptr;
  QPushButton* resetAllButton = nullptr;
  QPushButton* axesButton = nullptr;

  // Кнопки видов камеры:
  QPushButton* frontViewButton = nullptr;
  QPushButton* backViewButton = nullptr;
  QPushButton* leftViewButton = nullptr;
  QPushButton* rightViewButton = nullptr;
  QPushButton* topViewButton = nullptr;
  QPushButton* bottomViewButton = nullptr;

  // Кнопки трансформаций:
  QPushButton* moveXButton = nullptr;
  QPushButton* moveYButton = nullptr;
  QPushButton* moveZButton = nullptr;
  QPushButton* rotateXButton = nullptr;
  QPushButton* rotateYButton = nullptr;
  QPushButton* rotateZButton = nullptr;
  QPushButton* scaleButton = nullptr;

  // Кнопки цветов света
  QPushButton* ambientColorButton = nullptr;
  QPushButton* diffuseColorButton = nullptr;
  QPushButton* specularColorButton = nullptr;

  // Кнопки цветов материала
  QPushButton* matAmbientButton = nullptr;
  QPushButton* matDiffuseButton = nullptr;
  QPushButton* matSpecularButton = nullptr;
  QPushButton* matEmissionButton = nullptr;

  // Экспорт:
  QPushButton* takeJpegButton = nullptr;
  QPushButton* takeJpgButton = nullptr;
  QPushButton* takeBmpButton = nullptr;
  QPushButton* takePngButton = nullptr;
  QPushButton* takeGifButton = nullptr;

  // Поля ввода:
  QLineEdit* moveXEdit = nullptr;
  QLineEdit* moveYEdit = nullptr;
  QLineEdit* moveZEdit = nullptr;
  QLineEdit* rotateXEdit = nullptr;
  QLineEdit* rotateYEdit = nullptr;
  QLineEdit* rotateZEdit = nullptr;
  QLineEdit* scaleEdit = nullptr;

  // Двойные спин-боксы
  QDoubleSpinBox* lightPosXSpin = nullptr;
  QDoubleSpinBox* lightPosYSpin = nullptr;
  QDoubleSpinBox* lightPosZSpin = nullptr;

  // История:
  QPushButton* undoButton = nullptr;
  QPushButton* redoButton = nullptr;

  // Прогресс GIF:
  QProgressBar* gifProgressBar_ = nullptr;

 private slots:
  /// \brief Построить UI (вызов из конструктора).
  void setupUI();

  /// \brief Функция-помощник для навигации в приложении.
  void showKeyboardHelp();

  /// \brief Настроить хоткеи через QShortcut + QKeySequence (Ctrl+Z/Y, 1–6, W,
  /// R и т.п.).
  void setupKeyboardShortcuts();

 protected:
  /// \brief Сохранение настроек перед закрытием окна.
  void closeEvent(QCloseEvent* event) override;

  /// \brief Фильтр для выбора события.
  bool eventFilter(QObject* obj, QEvent* event) override;

  /// \brief Функции-переключатели.
  void toggleProjectionType();
  void toggleVertexDisplayType();
  void toggleLineType();
  void toggleLightType();
  void toggleNormals();
  void toggleSmoothNormals();
  void toggleRender();

  /// \brief Функции-увеличители/уменьшатели величин.
  void increaseVertexSize();
  void decreaseVertexSize();
  void increaseEdgeThickness();
  void decreaseEdgeThickness();
  void increaseNormalLength();
  void decreaseNormalLength();
  void increaseShininess();
  void decreaseShininess();
  void increaseRotationSpeed();
  void decreaseRotationSpeed();
  void pauseRotationSpeed();

  /// \brief Настроить хоткеи через встроенные QT-клавиши (Ctrl+Z/Y, 1–6, W, R и
  /// т.п.).
  void keyPressEvent(QKeyEvent* event) override;
};

}  // namespace s21

#endif  // CPP4_3DVIEWER_V2_0_VIEW_VIEW_H_
