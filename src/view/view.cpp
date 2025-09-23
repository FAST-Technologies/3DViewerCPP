/// \file
/// \brief Реализация главного окна и панели управления.

#include "view.h"

#include <QCloseEvent>
#include <QComboBox>
#include <QDebug>
#include <QFrame>
#include <QFont>
#include <QGridLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QKeySequence>
#include <QLabel>
#include <QLineEdit>
#include <QTextEdit>
#include <QMessageBox>
#include <QProgressBar>
#include <QPushButton>
#include <QScrollArea>
#include <QShortcut>
#include <QSlider>
#include <QSplitter>
#include <QTabWidget>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>

#include "../glwidget/glwidget.h"
#include "../settings_store/settings_store.h"

using namespace s21;

KeyboardHelpDialog::KeyboardHelpDialog(QWidget* parent) : QDialog(parent) {
  setWindowTitle("Справка по горячим клавишам");
  setMinimumSize(600, 400);

  QVBoxLayout* mainLayout = new QVBoxLayout(this);
  QTabWidget* tabWidget = new QTabWidget(this);
  mainLayout->addWidget(tabWidget);

  // Создаём моноширинный шрифт для единообразного отображения
  QFont font("Monospace", 10);
  font.setStyleHint(QFont::TypeWriter);

  // Вкладка "Управление файлами"
  QScrollArea* fileScroll = new QScrollArea();
  QWidget* fileTab = new QWidget();
  QVBoxLayout* fileLayout = new QVBoxLayout(fileTab);
  QTextEdit* fileText = new QTextEdit(fileTab);
  fileText->setReadOnly(true);
  fileText->setFont(font);
  fileText->setText(
      "Ctrl+O - Открыть OBJ файл\n"
      "Ctrl+Q / Esc - Выход");
  fileLayout->addWidget(fileText);
  fileScroll->setWidget(fileTab);
  fileScroll->setWidgetResizable(true);
  tabWidget->addTab(fileScroll, "Управление файлами");

  // Вкладка "Виды камеры"
  QScrollArea* cameraScroll = new QScrollArea();
  QWidget* cameraTab = new QWidget();
  QVBoxLayout* cameraLayout = new QVBoxLayout(cameraTab);
  QTextEdit* cameraText = new QTextEdit(cameraTab);
  cameraText->setReadOnly(true);
  cameraText->setFont(font);
  cameraText->setText(
      "1 - Спереди\n"
      "2 - Сзади\n"
      "3 - Слева\n"
      "4 - Справа\n"
      "5 - Сверху\n"
      "6 - Снизу\n"
      "R - Сброс камеры");
  cameraLayout->addWidget(cameraText);
  cameraScroll->setWidget(cameraTab);
  cameraScroll->setWidgetResizable(true);
  tabWidget->addTab(cameraScroll, "Виды камеры");

  // Вкладка "Режимы отображения"
  QScrollArea* displayScroll = new QScrollArea();
  QWidget* displayTab = new QWidget();
  QVBoxLayout* displayLayout = new QVBoxLayout(displayTab);
  QTextEdit* displayText = new QTextEdit(displayTab);
  displayText->setReadOnly(true);
  displayText->setFont(font);
  displayText->setText(
      "Ctrl+W - Переключить wireframe/solid\n"
      "P - Переключить тип проекции (центральная/параллельная)\n"
      "Ctrl+V - Переключить отображение вершин (нет/круг/квадрат)\n"
      "T - Переключить тип линий (сплошные/пунктир/штрихпунктир)\n"
      "A - Показать/скрыть оси координат\n"
      "F11/Ctrl+F - Полноэкранный режим");
  displayLayout->addWidget(displayText);
  displayScroll->setWidget(displayTab);
  displayScroll->setWidgetResizable(true);
  tabWidget->addTab(displayScroll, "Режимы отображения");

  // Вкладка "Освещение и материалы"
  QScrollArea* lightingScroll = new QScrollArea();
  QWidget* lightingTab = new QWidget();
  QVBoxLayout* lightingLayout = new QVBoxLayout(lightingTab);
  QTextEdit* lightingText = new QTextEdit(lightingTab);
  lightingText->setReadOnly(true);
  lightingText->setFont(font);
  lightingText->setText(
      "Alt+B - Изменение цвета фона\n"
      "Alt+E - Изменение цвета рёбер\n"
      "Alt+V - Изменение цвета вершин\n"
      "Ctrl+L - Включить/выключить освещение\n"
      "Shift+L - Переключить тип света (направленный/точечный/прожектор)\n"
      "Ctrl+N - Показать/скрыть нормали\n"
      "Shift+N - Включить/выключить сглаживание нормалей\n"
      "Ctrl+T - Переключить двусторонний рендеринг\n"
      "H+Left - Уменьшение величины блеска\n"
      "H+Right - Увеличение величины блеска\n"
      "N+Left - Уменьшение длины нормали\n"
      "N+Right - Увеличение длины нормали\n"
      "Alt+A - Цвет окружающего света\n"
      "Alt+D - Цвет диффузного света\n"
      "Alt+S - Цвет бликов света\n"
      "Ctrl+A - Цвет окружающего материала\n"
      "Ctrl+D - Цвет диффузного материала\n"
      "Ctrl+S - Цвет бликов материала\n"
      "Ctrl+E - Цвет свечения материала");
  lightingLayout->addWidget(lightingText);
  lightingScroll->setWidget(lightingTab);
  lightingScroll->setWidgetResizable(true);
  tabWidget->addTab(lightingScroll, "Освещение и материалы");

  // Вкладка "Размеры элементов"
  QScrollArea* sizeScroll = new QScrollArea();
  QWidget* sizeTab = new QWidget();
  QVBoxLayout* sizeLayout = new QVBoxLayout(sizeTab);
  QTextEdit* sizeText = new QTextEdit(sizeTab);
  sizeText->setReadOnly(true);
  sizeText->setFont(font);
  sizeText->setText(
      "E, затем Right/Left/L/R - Увеличить/уменьшить толщину рёбер\n"
      "V, затем Right/Left/L/R - Увеличить/уменьшить размер вершин");
  sizeLayout->addWidget(sizeText);
  sizeScroll->setWidget(sizeTab);
  sizeScroll->setWidgetResizable(true);
  tabWidget->addTab(sizeScroll, "Размеры элементов");

  // Вкладка "Скорость анимации"
  QScrollArea* animScroll = new QScrollArea();
  QWidget* animTab = new QWidget();
  QVBoxLayout* animLayout = new QVBoxLayout(animTab);
  QTextEdit* animText = new QTextEdit(animTab);
  animText->setReadOnly(true);
  animText->setFont(font);
  animText->setText(
      "↑/↓ - Изменить скорость вращения\n"
      "Пробел - Пауза/воспроизведение");
  animLayout->addWidget(animText);
  animScroll->setWidget(animTab);
  animScroll->setWidgetResizable(true);
  tabWidget->addTab(animScroll, "Скорость анимации");

  // Вкладка "Трансформации"
  QScrollArea* transformScroll = new QScrollArea();
  QWidget* transformTab = new QWidget();
  QVBoxLayout* transformLayout = new QVBoxLayout(transformTab);
  QTextEdit* transformText = new QTextEdit(transformTab);
  transformText->setReadOnly(true);
  transformText->setFont(font);
  transformText->setText(
      "X, затем:\n"
      "  L/R - Переместить влево/вправо по оси X\n"
      "  U/D - Повернуть вверх/вниз по оси X\n"
      "  W/S - Переместить свет вперед/назад по оси X\n\n"
      "Y, затем:\n"
      "  L/R - Переместить вниз/вверх по оси Y\n"
      "  U/D - Повернуть вниз/вверх по оси Y\n"
      "  W/S - Переместить свет вниз/вверх по оси Y\n\n"
      "Z, затем:\n"
      "  L/R - Переместить назад/вперед по оси Z\n"
      "  U/D - Повернуть вниз/вверх по оси Z\n"
      "  W/S - Переместить свет назад/вперед по оси Z");
  transformLayout->addWidget(transformText);
  transformScroll->setWidget(transformTab);
  transformScroll->setWidgetResizable(true);
  tabWidget->addTab(transformScroll, "Трансформации");

  // Вкладка "Масштабирование"
  QScrollArea* scaleScroll = new QScrollArea();
  QWidget* scaleTab = new QWidget();
  QVBoxLayout* scaleLayout = new QVBoxLayout(scaleTab);
  QTextEdit* scaleText = new QTextEdit(scaleTab);
  scaleText->setReadOnly(true);
  scaleText->setFont(font);
  scaleText->setText(
      "+ - Увеличить масштаб\n"
      "- - Уменьшить масштаб\n"
      "0 - Сброс масштаба");
  scaleLayout->addWidget(scaleText);
  scaleScroll->setWidget(scaleTab);
  scaleScroll->setWidgetResizable(true);
  tabWidget->addTab(scaleScroll, "Масштабирование");

  // Вкладка "История"
  QScrollArea* historyScroll = new QScrollArea();
  QWidget* historyTab = new QWidget();
  QVBoxLayout* historyLayout = new QVBoxLayout(historyTab);
  QTextEdit* historyText = new QTextEdit(historyTab);
  historyText->setReadOnly(true);
  historyText->setFont(font);
  historyText->setText(
      "Ctrl+Z - Отмена\n"
      "Ctrl+Y - Повтор");
  historyLayout->addWidget(historyText);
  historyScroll->setWidget(historyTab);
  historyScroll->setWidgetResizable(true);
  tabWidget->addTab(historyScroll, "История");

  // Вкладка "Экспорт"
  QScrollArea* exportScroll = new QScrollArea();
  QWidget* exportTab = new QWidget();
  QVBoxLayout* exportLayout = new QVBoxLayout(exportTab);
  QTextEdit* exportText = new QTextEdit(exportTab);
  exportText->setReadOnly(true);
  exportText->setFont(font);
  exportText->setText(
      "Ctrl+P - Сохранить PNG\n"
      "Ctrl+M - Сохранить JPEG\n"
      "Ctrl+J - Сохранить JPG\n"
      "Ctrl+B - Сохранить BMP\n"
      "Ctrl+G - Записать GIF");
  exportLayout->addWidget(exportText);
  exportScroll->setWidget(exportTab);
  exportScroll->setWidgetResizable(true);
  tabWidget->addTab(exportScroll, "Экспорт");

  // Вкладка "Интерфейс"
  QScrollArea* interfaceScroll = new QScrollArea();
  QWidget* interfaceTab = new QWidget();
  QVBoxLayout* interfaceLayout = new QVBoxLayout(interfaceTab);
  QTextEdit* interfaceText = new QTextEdit(interfaceTab);
  interfaceText->setReadOnly(true);
  interfaceText->setFont(font);
  interfaceText->setText(
      "Ctrl+H - Показать эту справку\n"
      "F+Shift - Переключить фокус на 3D-окно\n"
      "A - Переключить оси (альтернатива X)");
  interfaceLayout->addWidget(interfaceText);
  interfaceScroll->setWidget(interfaceTab);
  interfaceScroll->setWidgetResizable(true);
  tabWidget->addTab(interfaceScroll, "Интерфейс");

  // Примечание
  QTextEdit* noteText = new QTextEdit(this);
  noteText->setReadOnly(true);
  noteText->setFont(font);
  noteText->setText("Примечание: Для управления скоростью анимации кликните на 3D-окно.");
  noteText->setMaximumHeight(50);
  mainLayout->addWidget(noteText);

  // Кнопка закрытия
  QPushButton* closeButton = new QPushButton("Закрыть", this);
  connect(closeButton, &QPushButton::clicked, this, &QDialog::accept);
  mainLayout->addWidget(closeButton);
}

View::View(QWidget* parent) : QMainWindow(parent) {
  setupUI();
  setFocusPolicy(Qt::StrongFocus);
  setFocus();
  glWidget->setFocusPolicy(Qt::StrongFocus);

  connect(glWidget, &GLWidget::cameraRotated, this, &View::cameraRotated);
  connect(glWidget, &GLWidget::cameraDistanceChanged, this,
          &View::cameraDistanceChanged);
}

View::~View() = default;

void View::setupUI() {
  setWindowTitle("3D Viewer");
  setMinimumSize(1200, 1000);

  QWidget* centralWidget = new QWidget(this);
  setCentralWidget(centralWidget);

  QSplitter* mainSplitter = new QSplitter(Qt::Vertical, centralWidget);
  QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);
  mainLayout->addWidget(mainSplitter);

  glWidget = new GLWidget(this);
  glWidget->setMinimumSize(800, 350);

  glWidget->installEventFilter(this);

  mainSplitter->addWidget(glWidget);

  QWidget* controlWidget = new QWidget();
  controlWidget->setMaximumHeight(480);
  controlWidget->setMinimumHeight(400);
  mainSplitter->addWidget(controlWidget);

  QVBoxLayout* controlMainLayout = new QVBoxLayout(controlWidget);
  controlMainLayout->setSpacing(5);
  controlMainLayout->setContentsMargins(5, 5, 5, 5);

  // === Верхняя панель управления ===
  QGroupBox* fileGroup = new QGroupBox("Управление", controlWidget);
  fileGroup->setMaximumHeight(100);
  QGridLayout* fileLayout = new QGridLayout(fileGroup);
  fileLayout->setSpacing(5);

  openButton = new QPushButton("Открыть OBJ", fileGroup);
  resetButton = new QPushButton("Сброс камеры", fileGroup);
  wireframeButton = new QPushButton("Каркасная модель", fileGroup);
  colorButton = new QPushButton("Цвет фона", fileGroup);
  edgeColorButton = new QPushButton("Цвет рёбер", fileGroup);
  vertexColorButton = new QPushButton("Цвет вершин", fileGroup);
  resetAllButton = new QPushButton("Сброс настроек", fileGroup);
  axesButton = new QPushButton("Оси: ВЫКЛ", fileGroup);

  fileLayout->addWidget(openButton, 0, 0);
  fileLayout->addWidget(resetButton, 0, 1);
  fileLayout->addWidget(wireframeButton, 0, 2);
  fileLayout->addWidget(axesButton, 0, 3);
  fileLayout->addWidget(colorButton, 1, 0);
  fileLayout->addWidget(edgeColorButton, 1, 1);
  fileLayout->addWidget(vertexColorButton, 1, 2);
  fileLayout->addWidget(resetAllButton, 1, 3);

  connect(openButton, &QPushButton::clicked, this,
          [this]() { emit openFileRequested(); });
  connect(resetButton, &QPushButton::clicked, this,
          [this]() { emit resetCameraRequested(); });
  connect(wireframeButton, &QPushButton::clicked, this,
          [this]() { emit toggleWireframe(); });
  connect(colorButton, &QPushButton::clicked, this,
          [this]() { emit backgroundColorChanged(); });
  connect(edgeColorButton, &QPushButton::clicked, this,
          [this]() { emit edgeColorChanged(); });
  connect(vertexColorButton, &QPushButton::clicked, this,
          [this]() { emit vertexColorChanged(); });
  connect(resetAllButton, &QPushButton::clicked, this,
          [this]() { resetAllSettings(); });
  connect(axesButton, &QPushButton::clicked, this, [this]() {
    glWidget->toggleAxes();
    setAxesButtonText(glWidget->isAxesVisible());
  });

  controlMainLayout->addWidget(fileGroup);

  QTabWidget* tabWidget = new QTabWidget(controlWidget);
  tabWidget->setMaximumHeight(450);

  // === Вкладка "Настройки" ===
  QWidget* settingsTab = new QWidget();
  QScrollArea* settingsScrollArea = new QScrollArea();
  settingsScrollArea->setWidget(settingsTab);
  settingsScrollArea->setWidgetResizable(true);
  settingsScrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
  settingsScrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

  QGridLayout* settingsLayout = new QGridLayout(settingsTab);
  settingsLayout->setSpacing(3);

  speedTitle = new QLabel("Скорость вращения:", settingsTab);
  rotationSpeedSlider = new QSlider(Qt::Horizontal, settingsTab);
  rotationSpeedSlider->setRange(0, 50);
  rotationSpeedSlider->setSingleStep(1);
  rotationSpeedSlider->setValue(10);
  rotationSpeedSlider->setMinimumWidth(120);
  speedLabel = new QLabel("Скорость: 1.0", settingsTab);
  speedLabel->setMinimumWidth(100);

  settingsLayout->addWidget(speedTitle, 0, 0);
  settingsLayout->addWidget(rotationSpeedSlider, 0, 1);
  settingsLayout->addWidget(speedLabel, 0, 2);

  edgeThicknessTitle = new QLabel("Толщина рёбер:", settingsTab);
  edgeThicknessSlider = new QSlider(Qt::Horizontal, settingsTab);
  edgeThicknessSlider->setRange(1, 50);
  edgeThicknessSlider->setSingleStep(1);
  edgeThicknessSlider->setValue(10);
  edgeThicknessSlider->setMinimumWidth(120);
  edgeThicknessLabel = new QLabel("Толщина: 1.0", settingsTab);
  edgeThicknessLabel->setMinimumWidth(100);

  settingsLayout->addWidget(edgeThicknessTitle, 1, 0);
  settingsLayout->addWidget(edgeThicknessSlider, 1, 1);
  settingsLayout->addWidget(edgeThicknessLabel, 1, 2);

  vertexSizeTitle = new QLabel("Размер вершин:", settingsTab);
  vertexSizeSlider = new QSlider(Qt::Horizontal, settingsTab);
  vertexSizeSlider->setRange(2, 40);
  vertexSizeSlider->setSingleStep(1);
  vertexSizeSlider->setValue(10);
  vertexSizeSlider->setMinimumWidth(120);
  vertexSizeLabel = new QLabel("Размер: 5.0", settingsTab);
  vertexSizeLabel->setMinimumWidth(100);

  settingsLayout->addWidget(vertexSizeTitle, 2, 0);
  settingsLayout->addWidget(vertexSizeSlider, 2, 1);
  settingsLayout->addWidget(vertexSizeLabel, 2, 2);

  lineTypeLabel = new QLabel("Тип линий:", settingsTab);
  lineTypeCombo = new QComboBox(settingsTab);
  lineTypeCombo->addItem("Сплошные (скрытые пунктир)",
                         static_cast<int>(LineType::SOLID));
  lineTypeCombo->addItem("Пунктирные", static_cast<int>(LineType::DASHED));
  lineTypeCombo->addItem("Штрихпунктирные",
                         static_cast<int>(LineType::DOTDASH));
  lineTypeCombo->setCurrentIndex(0);
  lineTypeCombo->setMaximumWidth(250);
  lineTypeCombo->setMinimumWidth(200);

  settingsLayout->addWidget(lineTypeLabel, 3, 0);
  settingsLayout->addWidget(lineTypeCombo, 3, 1);

  projectionLabel = new QLabel("Тип проекции:", settingsTab);
  projectionCombo = new QComboBox(settingsTab);
  projectionCombo->addItem("Центральная (перспективная)",
                           static_cast<int>(ProjectionType::PERSPECTIVE));
  projectionCombo->addItem("Параллельная (ортогональная)",
                           static_cast<int>(ProjectionType::ORTHOGONAL));
  projectionCombo->setCurrentIndex(0);
  projectionCombo->setMaximumWidth(250);

  settingsLayout->addWidget(projectionLabel, 4, 0);
  settingsLayout->addWidget(projectionCombo, 4, 1);

  vertexDisplayLabel = new QLabel("Отображение вершин:", settingsTab);
  vertexDisplayCombo = new QComboBox(settingsTab);
  vertexDisplayCombo->addItem("Отсутствует",
                              static_cast<int>(VertexDisplayType::NONE));
  vertexDisplayCombo->addItem("Круг",
                              static_cast<int>(VertexDisplayType::CIRCLE));
  vertexDisplayCombo->addItem("Квадрат",
                              static_cast<int>(VertexDisplayType::SQUARE));
  vertexDisplayCombo->setCurrentIndex(0);
  vertexDisplayCombo->setMaximumWidth(250);

  settingsLayout->addWidget(vertexDisplayLabel, 5, 0);
  settingsLayout->addWidget(vertexDisplayCombo, 5, 1);

  rotationTimeLabel = new QLabel("Время: 0.00 сек", settingsTab);
  settingsLayout->addWidget(rotationTimeLabel, 5, 2);

  connect(rotationSpeedSlider, &QSlider::valueChanged, this, [this](int value) {
    float speed = value / 10.0f;
    speedLabel->setText(QString("Скорость вращения: %1").arg(speed, 0, 'f', 1));
    emit rotationSpeedChanged(value);
  });

  connect(edgeThicknessSlider, &QSlider::valueChanged, this, [this](int value) {
    float thickness = value / 10.0f;
    edgeThicknessLabel->setText(
        QString("Толщина рёбер: %1").arg(thickness, 0, 'f', 1));
    emit edgeThicknessChanged(value);
  });

  connect(vertexSizeSlider, &QSlider::valueChanged, this, [this](int value) {
    float size = value / 2.0f;
    vertexSizeLabel->setText(QString("Размер вершин: %1").arg(size, 0, 'f', 1));
    emit vertexSizeChanged(value);
  });

  connect(lineTypeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
          this, [this](int index) { emit lineTypeChanged(index); });

  connect(projectionCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
          this, [this](int index) {
            ProjectionType type = static_cast<ProjectionType>(
                projectionCombo->itemData(index).toInt());
            glWidget->setProjectionType(type);
            emit projectionTypeChanged(type);
          });

  connect(vertexDisplayCombo,
          QOverload<int>::of(&QComboBox::currentIndexChanged), this,
          [this](int index) {
            VertexDisplayType type = static_cast<VertexDisplayType>(
                vertexDisplayCombo->itemData(index).toInt());
            glWidget->setVertexDisplayType(type);
            emit vertexDisplayTypeChanged(type);
          });

  tabWidget->addTab(settingsScrollArea, "Настройки");

  // === Вкладка "Виды камеры" ===
  QWidget* viewTab = new QWidget();
  QGridLayout* viewLayout = new QGridLayout(viewTab);
  viewLayout->setSpacing(3);

  frontViewButton = new QPushButton("Спереди", viewTab);
  backViewButton = new QPushButton("Сзади", viewTab);
  leftViewButton = new QPushButton("Слева", viewTab);
  rightViewButton = new QPushButton("Справа", viewTab);
  topViewButton = new QPushButton("Сверху", viewTab);
  bottomViewButton = new QPushButton("Снизу", viewTab);

  viewLayout->addWidget(frontViewButton, 0, 0);
  viewLayout->addWidget(backViewButton, 0, 1);
  viewLayout->addWidget(leftViewButton, 0, 2);
  viewLayout->addWidget(rightViewButton, 1, 0);
  viewLayout->addWidget(topViewButton, 1, 1);
  viewLayout->addWidget(bottomViewButton, 1, 2);

  connect(frontViewButton, &QPushButton::clicked, this, [this]() {
    glWidget->setViewFront();
    emit cameraViewChanged("front");
  });
  connect(backViewButton, &QPushButton::clicked, this, [this]() {
    glWidget->setViewBack();
    emit cameraViewChanged("back");
  });
  connect(leftViewButton, &QPushButton::clicked, this, [this]() {
    glWidget->setViewLeft();
    emit cameraViewChanged("left");
  });
  connect(rightViewButton, &QPushButton::clicked, this, [this]() {
    glWidget->setViewRight();
    emit cameraViewChanged("right");
  });
  connect(topViewButton, &QPushButton::clicked, this, [this]() {
    glWidget->setViewTop();
    emit cameraViewChanged("top");
  });
  connect(bottomViewButton, &QPushButton::clicked, this, [this]() {
    glWidget->setViewBottom();
    emit cameraViewChanged("bottom");
  });

  tabWidget->addTab(viewTab, "Виды камер");

  // === Вкладка "Настройка света" ===
  QWidget* lightingTab = new QWidget();
  QScrollArea* lightingScrollArea = new QScrollArea();
  lightingScrollArea->setWidget(lightingTab);
  lightingScrollArea->setWidgetResizable(true);
  lightingScrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

  QVBoxLayout* lightingLayout = new QVBoxLayout(lightingTab);
  lightingLayout->setSpacing(5);

  // Группа освещения
  QGroupBox* lightGroup = new QGroupBox("Настройки света", lightingTab);
  QGridLayout* lightLayout = new QGridLayout(lightGroup);
  lightLayout->setSpacing(3);

  // Включение / выключение освещения
  lightingEnabledCheck = new QCheckBox("Включить освещение", lightGroup);
  lightingEnabledCheck->setChecked(true);
  lightLayout->addWidget(lightingEnabledCheck, 0, 0, 1, 2);

  // Тип света
  lightTypeLabel = new QLabel("Тип света:", lightGroup);
  lightTypeCombo = new QComboBox(lightGroup);
  lightTypeCombo->addItem("Направленный",
                          static_cast<int>(LightType::DIRECTIONAL));
  lightTypeCombo->addItem("Точеченый", static_cast<int>(LightType::POINT));
  lightTypeCombo->addItem("Прожектор", static_cast<int>(LightType::SPOT));
  lightLayout->addWidget(lightTypeLabel, 1, 0);
  lightLayout->addWidget(lightTypeCombo, 1, 1);

  lightPosLabel = new QLabel("Позиция света:", lightGroup);
  lightPosXSpin = new QDoubleSpinBox(lightGroup);
  lightPosYSpin = new QDoubleSpinBox(lightGroup);
  lightPosZSpin = new QDoubleSpinBox(lightGroup);

  lightPosXSpin->setRange(-10.0, 10.0);
  lightPosYSpin->setRange(-10.0, 10.0);
  lightPosZSpin->setRange(-10.0, 10.0);
  lightPosXSpin->setValue(2.0);
  lightPosYSpin->setValue(4.0);
  lightPosZSpin->setValue(2.0);
  lightPosXSpin->setSingleStep(0.1);
  lightPosYSpin->setSingleStep(0.1);
  lightPosZSpin->setSingleStep(0.1);

  QHBoxLayout* lightPosLayout = new QHBoxLayout();
  lightPosLayout->addWidget(new QLabel("X:"));
  lightPosLayout->addWidget(lightPosXSpin);
  lightPosLayout->addWidget(new QLabel("Y:"));
  lightPosLayout->addWidget(lightPosYSpin);
  lightPosLayout->addWidget(new QLabel("Z:"));
  lightPosLayout->addWidget(lightPosZSpin);

  lightLayout->addWidget(lightPosLabel, 2, 0);
  lightLayout->addLayout(lightPosLayout, 2, 1);

  // Цвета света
  ambientColorButton = new QPushButton("Окружающий", lightGroup);
  diffuseColorButton = new QPushButton("Диффузный", lightGroup);
  specularColorButton = new QPushButton("Блики", lightGroup);

  QHBoxLayout* lightColorLayout = new QHBoxLayout();
  lightColorLayout->addWidget(ambientColorButton);
  lightColorLayout->addWidget(diffuseColorButton);
  lightColorLayout->addWidget(specularColorButton);

  lightColorLabel = new QLabel("Цвета света:", lightGroup);
  lightLayout->addWidget(lightColorLabel, 3, 0);
  lightLayout->addLayout(lightColorLayout, 3, 1);

  lightingLayout->addWidget(lightGroup);

  // Группа материалов
  QGroupBox* materialGroup = new QGroupBox("Настройки материала", lightingTab);
  QGridLayout* materialLayout = new QGridLayout(materialGroup);
  materialLayout->setSpacing(3);

  // Цвета материала
  matAmbientButton = new QPushButton("Окружающий", materialGroup);
  matDiffuseButton = new QPushButton("Диффузный", materialGroup);
  matSpecularButton = new QPushButton("Блики", materialGroup);
  matEmissionButton = new QPushButton("Свечение", materialGroup);

  QHBoxLayout* matColorLayout = new QHBoxLayout();
  matColorLayout->addWidget(matAmbientButton);
  matColorLayout->addWidget(matDiffuseButton);
  matColorLayout->addWidget(matSpecularButton);
  matColorLayout->addWidget(matEmissionButton);

  materialColorLabel = new QLabel("Цвета материала:", materialGroup);
  materialLayout->addWidget(materialColorLabel, 0, 0);
  materialLayout->addLayout(matColorLayout, 0, 1);

  // Блеск материала
  shininessLabel = new QLabel("Блеск:", materialGroup);
  shininessSlider = new QSlider(Qt::Horizontal, materialGroup);
  shininessSlider->setRange(1, 128);
  shininessSlider->setValue(32);
  shininessValueLabel = new QLabel("32", materialGroup);

  twoSidedRenderingCheck =
      new QCheckBox("Двусторонний рендеринг", materialGroup);
  materialLayout->addWidget(twoSidedRenderingCheck, 2, 0, 1, 2);

  QHBoxLayout* shininessLayout = new QHBoxLayout();
  shininessLayout->addWidget(shininessSlider);
  shininessLayout->addWidget(shininessValueLabel);

  materialLayout->addWidget(shininessLabel, 1, 0);
  materialLayout->addLayout(shininessLayout, 1, 1);

  lightingLayout->addWidget(materialGroup);

  // Группа нормалей
  QGroupBox* normalGroup = new QGroupBox("Отображение нормалей", lightingTab);
  QGridLayout* normalLayout = new QGridLayout(normalGroup);

  showNormalsCheck = new QCheckBox("Показать нормали", normalGroup);
  smoothNormalsCheck = new QCheckBox("Сглаживание нормалей", normalGroup);
  smoothNormalsCheck->setChecked(true);
  normalLengthLabel = new QLabel("Длина нормалей:", normalGroup);
  normalLengthSlider = new QSlider(Qt::Horizontal, normalGroup);
  normalLengthSlider->setRange(1, 50);
  normalLengthSlider->setValue(10);
  normalLengthValueLabel = new QLabel("0.1", normalGroup);

  QHBoxLayout* normalLengthLayout = new QHBoxLayout();
  normalLengthLayout->addWidget(normalLengthSlider);
  normalLengthLayout->addWidget(normalLengthValueLabel);

  normalLayout->addWidget(showNormalsCheck, 0, 0);
  normalLayout->addWidget(smoothNormalsCheck, 0, 1);
  normalLayout->addWidget(normalLengthLabel, 1, 0);
  normalLayout->addLayout(normalLengthLayout, 1, 1);

  lightingLayout->addWidget(normalGroup);
  lightingLayout->addStretch();

  tabWidget->addTab(lightingScrollArea, "Освещение");

  connect(lightingEnabledCheck, &QCheckBox::toggled, this,
          [this](bool checked) {
            glWidget->getLightingSystem().setLightingEnabled(checked);
            glWidget->update();
            emit lightingEnabledChanged(checked);
          });

  connect(twoSidedRenderingCheck, &QCheckBox::toggled, this,
          [this](bool checked) {
            glWidget->setTwoSidedRendering(checked);
            glWidget->update();
            emit twoSidedRenderingChanged(checked);
          });

  connect(lightTypeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
          this, [this](int index) {
            Light& light = glWidget->getLightingSystem().getMainLight();
            light.type = static_cast<s21::LightType>(
                lightTypeCombo->itemData(index).toInt());
            glWidget->update();
            emit lightTypeChanged(index);
          });

  connect(lightPosXSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
          this, [this](double value) {
            Light& light = glWidget->getLightingSystem().getMainLight();
            light.position.setX(static_cast<float>(value));
            glWidget->update();
            emit lightPositionChanged("X", static_cast<float>(value));
          });

  connect(lightPosYSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
          this, [this](double value) {
            Light& light = glWidget->getLightingSystem().getMainLight();
            light.position.setY(static_cast<float>(value));
            glWidget->update();
            emit lightPositionChanged("Y", static_cast<float>(value));
          });

  connect(lightPosZSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
          this, [this](double value) {
            Light& light = glWidget->getLightingSystem().getMainLight();
            light.position.setZ(static_cast<float>(value));
            glWidget->update();
            emit lightPositionChanged("Z", static_cast<float>(value));
          });

  connect(ambientColorButton, &QPushButton::clicked, this, [this]() {
    Light& light = glWidget->getLightingSystem().getMainLight();
    QColor currentColor(light.ambient.x() * 255, light.ambient.y() * 255,
                        light.ambient.z() * 255);
    QColor color =
        QColorDialog::getColor(currentColor, this, "Окружающий свет");
    if (color.isValid()) {
      light.setAmbientColor(color);
      glWidget->update();
      emit lightAmbientChanged();
    }
  });

  connect(diffuseColorButton, &QPushButton::clicked, this, [this]() {
    Light& light = glWidget->getLightingSystem().getMainLight();
    QColor currentColor(light.diffuse.x() * 255, light.diffuse.y() * 255,
                        light.diffuse.z() * 255);
    QColor color = QColorDialog::getColor(currentColor, this, "Диффузный свет");
    if (color.isValid()) {
      light.setDiffuseColor(color);
      glWidget->update();
      emit lightDiffuseChanged();
    }
  });

  connect(specularColorButton, &QPushButton::clicked, this, [this]() {
    Light& light = glWidget->getLightingSystem().getMainLight();
    QColor currentColor(light.specular.x() * 255, light.specular.y() * 255,
                        light.specular.z() * 255);
    QColor color = QColorDialog::getColor(currentColor, this, "Блики света");
    if (color.isValid()) {
      light.setSpecularColor(color);
      glWidget->update();
      emit lightSpecularChanged();
    }
  });

  connect(matAmbientButton, &QPushButton::clicked, this, [this]() {
    Material& material = glWidget->getLightingSystem().getMaterial();
    QColor currentColor(material.ambient.x() * 255, material.ambient.y() * 255,
                        material.ambient.z() * 255);
    QColor color =
        QColorDialog::getColor(currentColor, this, "Окружающий материал");
    if (color.isValid()) {
      material.setAmbientColor(color);
      glWidget->update();
      emit materialAmbientChanged();
    }
  });

  connect(matDiffuseButton, &QPushButton::clicked, this, [this]() {
    Material& material = glWidget->getLightingSystem().getMaterial();
    QColor currentColor(material.diffuse.x() * 255, material.diffuse.y() * 255,
                        material.diffuse.z() * 255);
    QColor color =
        QColorDialog::getColor(currentColor, this, "Диффузный материал");
    if (color.isValid()) {
      material.setDiffuseColor(color);
      glWidget->update();
      emit materialDiffuseChanged();
    }
  });

  connect(matSpecularButton, &QPushButton::clicked, this, [this]() {
    Material& material = glWidget->getLightingSystem().getMaterial();
    QColor currentColor(material.specular.x() * 255,
                        material.specular.y() * 255,
                        material.specular.z() * 255);
    QColor color =
        QColorDialog::getColor(currentColor, this, "Блики материала");
    if (color.isValid()) {
      material.setSpecularColor(color);
      glWidget->update();
      emit materialSpecularChanged();
    }
  });

  connect(matEmissionButton, &QPushButton::clicked, this, [this]() {
    Material& material = glWidget->getLightingSystem().getMaterial();
    QColor currentColor(material.emission.x() * 255,
                        material.emission.y() * 255,
                        material.emission.z() * 255);
    QColor color =
        QColorDialog::getColor(currentColor, this, "Свечение материала");
    if (color.isValid()) {
      material.setEmissionColor(color);
      glWidget->update();
      emit materialEmissionChanged();
    }
  });

  connect(shininessSlider, &QSlider::valueChanged, this, [this](int value) {
    Material& material = glWidget->getLightingSystem().getMaterial();
    material.shininess = static_cast<float>(value);
    shininessValueLabel->setText(QString::number(value));
    glWidget->update();
    emit materialShininessChanged(value);
  });

  connect(showNormalsCheck, &QCheckBox::toggled, this, [this](bool checked) {
    glWidget->getLightingSystem().setShowNormals(checked);
    glWidget->update();
    emit showNormalsChanged(checked);
  });

  connect(smoothNormalsCheck, &QCheckBox::toggled, this, [this](bool checked) {
    glWidget->getLightingSystem().setSmoothNormals(checked);
    glWidget->update();
    emit smoothNormalsChanged(checked);
  });

  connect(normalLengthSlider, &QSlider::valueChanged, this, [this](int value) {
    float length = value / 100.0f;  // 0.01 - 0.5
    glWidget->getLightingSystem().setNormalLength(length);
    normalLengthValueLabel->setText(QString::number(length, 'f', 2));
    glWidget->update();
    emit normalLengthChanged(length);
  });

  // === Вкладка "Трансформации" ===
  QWidget* transformTab = new QWidget();
  QScrollArea* transformScrollArea = new QScrollArea();
  transformScrollArea->setWidget(transformTab);
  transformScrollArea->setWidgetResizable(true);
  transformScrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

  QGridLayout* transformLayout = new QGridLayout(transformTab);
  transformLayout->setSpacing(2);

  QLabel* moveLabel = new QLabel("Перемещение:", transformTab);
  moveLabel->setStyleSheet("font-weight: bold;");
  transformLayout->addWidget(moveLabel, 0, 0, 1, 3);

  moveXButton = new QPushButton("Переместить X", transformTab);
  moveYButton = new QPushButton("Переместить Y", transformTab);
  moveZButton = new QPushButton("Переместить Z", transformTab);
  moveXEdit = new QLineEdit("1.0", transformTab);
  moveYEdit = new QLineEdit("1.0", transformTab);
  moveZEdit = new QLineEdit("1.0", transformTab);

  moveXButton->setMaximumWidth(120);
  moveYButton->setMaximumWidth(120);
  moveZButton->setMaximumWidth(120);
  moveXEdit->setMaximumWidth(90);
  moveYEdit->setMaximumWidth(90);
  moveZEdit->setMaximumWidth(90);

  transformLayout->addWidget(moveXButton, 1, 0);
  transformLayout->addWidget(moveXEdit, 1, 1);
  transformLayout->addWidget(moveYButton, 1, 2);
  transformLayout->addWidget(moveYEdit, 1, 3);
  transformLayout->addWidget(moveZButton, 1, 4);
  transformLayout->addWidget(moveZEdit, 1, 5);

  QLabel* rotateLabel = new QLabel("Поворот:", transformTab);
  rotateLabel->setStyleSheet("font-weight: bold;");
  transformLayout->addWidget(rotateLabel, 2, 0, 1, 3);

  rotateXButton = new QPushButton("Повернуть X", transformTab);
  rotateYButton = new QPushButton("Повернуть Y", transformTab);
  rotateZButton = new QPushButton("Повернуть Z", transformTab);
  rotateXEdit = new QLineEdit("45.0", transformTab);
  rotateYEdit = new QLineEdit("45.0", transformTab);
  rotateZEdit = new QLineEdit("45.0", transformTab);

  rotateXButton->setMaximumWidth(120);
  rotateYButton->setMaximumWidth(120);
  rotateZButton->setMaximumWidth(120);
  rotateXEdit->setMaximumWidth(90);
  rotateYEdit->setMaximumWidth(90);
  rotateZEdit->setMaximumWidth(90);

  transformLayout->addWidget(rotateXButton, 3, 0);
  transformLayout->addWidget(rotateXEdit, 3, 1);
  transformLayout->addWidget(rotateYButton, 3, 2);
  transformLayout->addWidget(rotateYEdit, 3, 3);
  transformLayout->addWidget(rotateZButton, 3, 4);
  transformLayout->addWidget(rotateZEdit, 3, 5);

  QLabel* scaleLabel = new QLabel("Масштаб:", transformTab);
  scaleLabel->setStyleSheet("font-weight: bold;");
  transformLayout->addWidget(scaleLabel, 4, 0, 1, 6);

  QWidget* scaleContainer = new QWidget(transformTab);
  QHBoxLayout* scaleLayout = new QHBoxLayout(scaleContainer);
  scaleLayout->setContentsMargins(0, 0, 0, 0);
  scaleLayout->setSpacing(5);

  scaleButton = new QPushButton("Масштаб", scaleContainer);
  scaleEdit = new QLineEdit("1.1", scaleContainer);
  scaleButton->setMaximumWidth(120);
  scaleEdit->setMaximumWidth(90);

  scaleLayout->addWidget(scaleButton);
  scaleLayout->addWidget(scaleEdit);
  scaleLayout->addStretch();

  transformLayout->addWidget(scaleContainer, 5, 0, 1, 6);

  connect(moveXButton, &QPushButton::clicked, this, [this]() {
    bool ok;
    float value = moveXEdit->text().toFloat(&ok);
    if (ok) {
      emit transformRequested(UserAction_t::MoveModel_X, value);
    } else {
      setStatus("Ошибка: неверное значение для перемещения по X");
    }
  });
  connect(moveYButton, &QPushButton::clicked, this, [this]() {
    bool ok;
    float value = moveYEdit->text().toFloat(&ok);
    if (ok) {
      emit transformRequested(UserAction_t::MoveModel_Y, value);
    } else {
      setStatus("Ошибка: неверное значение для перемещения по Y");
    }
  });
  connect(moveZButton, &QPushButton::clicked, this, [this]() {
    bool ok;
    float value = moveZEdit->text().toFloat(&ok);
    if (ok) {
      emit transformRequested(UserAction_t::MoveModel_Z, value);
    } else {
      setStatus("Ошибка: неверное значение для перемещения по Z");
    }
  });
  connect(rotateXButton, &QPushButton::clicked, this, [this]() {
    bool ok;
    float value = rotateXEdit->text().toFloat(&ok);
    if (ok) {
      emit transformRequested(UserAction_t::RotateModel_X, value);
    } else {
      setStatus("Ошибка: неверное значение для поворота по X");
    }
  });
  connect(rotateYButton, &QPushButton::clicked, this, [this]() {
    bool ok;
    float value = rotateYEdit->text().toFloat(&ok);
    if (ok) {
      emit transformRequested(UserAction_t::RotateModel_Y, value);
    } else {
      setStatus("Ошибка: неверное значение для поворота по Y");
    }
  });
  connect(rotateZButton, &QPushButton::clicked, this, [this]() {
    bool ok;
    float value = rotateZEdit->text().toFloat(&ok);
    if (ok) {
      emit transformRequested(UserAction_t::RotateModel_Z, value);
    } else {
      setStatus("Ошибка: неверное значение для поворота по Z");
    }
  });
  connect(scaleButton, &QPushButton::clicked, this, [this]() {
    bool ok;
    float value = scaleEdit->text().toFloat(&ok);
    if (ok) {
      emit transformRequested(UserAction_t::ScaleModel, value);
    } else {
      setStatus("Ошибка: неверное значение для масштаба модели");
    }
  });

  tabWidget->addTab(transformScrollArea, "Трансформации");

  // === Вкладка "Экспорт и История" ===
  QWidget* exportTab = new QWidget();
  QVBoxLayout* exportLayout = new QVBoxLayout(exportTab);
  exportLayout->setSpacing(5);

  QGroupBox* renderGroup = new QGroupBox("Экспорт изображений", exportTab);
  renderGroup->setMaximumHeight(60);
  QHBoxLayout* renderLayout = new QHBoxLayout(renderGroup);
  renderLayout->setSpacing(3);

  takeJpegButton = new QPushButton("JPEG", renderGroup);
  takeJpgButton = new QPushButton("JPG", renderGroup);
  takeBmpButton = new QPushButton("BMP", renderGroup);
  takePngButton = new QPushButton("PNG", renderGroup);
  takeGifButton = new QPushButton("GIF", renderGroup);

  takeJpegButton->setMaximumWidth(60);
  takeJpgButton->setMaximumWidth(60);
  takeBmpButton->setMaximumWidth(60);
  takePngButton->setMaximumWidth(60);
  takeGifButton->setMaximumWidth(60);

  renderLayout->addWidget(takeJpegButton);
  renderLayout->addWidget(takeJpgButton);
  renderLayout->addWidget(takeBmpButton);
  renderLayout->addWidget(takePngButton);
  renderLayout->addWidget(takeGifButton);
  renderLayout->addStretch();

  connect(takeJpegButton, &QPushButton::clicked, this,
          [this]() { emit takeImageRequest("JPEG"); });
  connect(takeJpgButton, &QPushButton::clicked, this,
          [this]() { emit takeImageRequest("JPG"); });
  connect(takeBmpButton, &QPushButton::clicked, this,
          [this]() { emit takeImageRequest("BMP"); });
  connect(takePngButton, &QPushButton::clicked, this,
          [this]() { emit takeImageRequest("PNG"); });
  connect(takeGifButton, &QPushButton::clicked, this, &View::recordGifRequest);

  exportLayout->addWidget(renderGroup);

  QGroupBox* historyGroup = new QGroupBox("История действий", exportTab);
  historyGroup->setMaximumHeight(60);
  QHBoxLayout* historyLayout = new QHBoxLayout(historyGroup);

  undoButton = new QPushButton("Отменить (Ctrl + Z)", historyGroup);
  redoButton = new QPushButton("Повторить (Ctrl + Y)", historyGroup);
  undoButton->setMaximumWidth(140);
  redoButton->setMaximumWidth(140);

  historyLayout->addWidget(undoButton);
  historyLayout->addWidget(redoButton);
  historyLayout->addStretch();

  connect(undoButton, &QPushButton::clicked, this, &View::undoRequested);
  connect(redoButton, &QPushButton::clicked, this, &View::redoRequested);

  exportLayout->addWidget(historyGroup);

  // Прогресс записи GIF
  gifStatusLabel_ = new QLabel("Запись GIF...");
  gifProgressBar_ = new QProgressBar();
  gifProgressBar_->setRange(0, 100);
  gifProgressBar_->setValue(0);
  gifStatusLabel_->setVisible(false);
  gifProgressBar_->setVisible(false);

  exportLayout->addWidget(gifStatusLabel_);
  exportLayout->addWidget(gifProgressBar_);
  exportLayout->addStretch();

  connect(this, &View::takeImageRequest, glWidget, &GLWidget::takeJpeg);
  connect(this, &View::recordGifRequest, glWidget, &GLWidget::recordGif);
  connect(glWidget, &GLWidget::saveStatus, this, &View::setStatus);

  tabWidget->addTab(exportTab, "Экспорт");

  controlMainLayout->addWidget(tabWidget);

  statusLabel = new QLabel("Готов к загрузке модели", centralWidget);
  statusLabel->setFrameStyle(QFrame::StyledPanel | QFrame::Sunken);
  statusLabel->setMargin(3);
  statusLabel->setMaximumHeight(25);
  mainLayout->addWidget(statusLabel);

  mainSplitter->setSizes({700, 400});
  mainSplitter->setStretchFactor(0, 3);
  mainSplitter->setStretchFactor(1, 1);

  // === Синхронизация контролов с сохранёнными настройками ===
  {
    const s21::UiSettings u = s21::SettingsStore::load();

    // Слайдеры: преобразуем реальные значения в шкалу UI
    rotationSpeedSlider->setValue(static_cast<int>(u.rotationSpeed * 10.0f));
    edgeThicknessSlider->setValue(static_cast<int>(u.edgeThickness * 10.0f));
    vertexSizeSlider->setValue(static_cast<int>(u.vertexSize * 2.0f));

    speedLabel->setText(
        QString("Скорость вращения: %1").arg(u.rotationSpeed, 0, 'f', 1));
    edgeThicknessLabel->setText(
        QString("Толщина рёбер: %1").arg(u.edgeThickness, 0, 'f', 1));
    vertexSizeLabel->setText(
        QString("Размер вершин: %1").arg(u.vertexSize, 0, 'f', 1));

    // Для shininess (int 1-128)
    shininessSlider->setValue(static_cast<int>(u.materialShininess));
    shininessValueLabel->setText(
        QString("Величина блеска: %1").arg(u.materialShininess, 0, 'f', 1));

    // Для normalLength (float 0.01-0.5 → slider 1-50)
    int normalSliderValue = static_cast<int>(u.normalLength * 100.0f);
    normalLengthSlider->setValue(normalSliderValue);
    normalLengthValueLabel->setText(
        QString("Величина длины нормали: %1").arg(u.normalLength, 0, 'f', 2));

    auto setComboByData = [](QComboBox* box, int data) {
      for (int i = 0; i < box->count(); ++i)
        if (box->itemData(i).toInt() == data) {
          box->setCurrentIndex(i);
          break;
        }
    };
    setComboByData(lineTypeCombo, u.lineType);
    setComboByData(projectionCombo, u.projectionType);
    setComboByData(vertexDisplayCombo, u.vertexDisplayType);

    setWireframeButtonText(u.wireframe ? "Сплошная модель"
                                       : "Каркасная модель");
  }
  updateControlsState();
  setupKeyboardShortcuts();
}

void View::updateControlsState() {
  bool wireframeMode = glWidget->wireframeChosen();
  bool hasModel = glWidget->hasModel();

  speedLabel->setEnabled(true);
  colorButton->setEnabled(true);
  axesButton->setEnabled(true);

  lineTypeCombo->setEnabled(wireframeMode && hasModel);
  lineTypeLabel->setEnabled(wireframeMode && hasModel);
  rotationSpeedSlider->setEnabled(hasModel);
  edgeThicknessSlider->setEnabled(hasModel);
  edgeThicknessLabel->setEnabled(hasModel);
  vertexSizeSlider->setEnabled(hasModel);
  vertexSizeLabel->setEnabled(hasModel);
  resetButton->setEnabled(hasModel);
  edgeColorButton->setEnabled(hasModel);
  vertexColorButton->setEnabled(hasModel);
  wireframeButton->setEnabled(hasModel);
  colorButton->setEnabled(hasModel);
  axesButton->setEnabled(hasModel);
  resetAllButton->setEnabled(hasModel);

  speedTitle->setEnabled(hasModel);
  edgeThicknessTitle->setEnabled(hasModel);
  vertexSizeTitle->setEnabled(hasModel);

  // Трансформации
  moveXButton->setEnabled(hasModel);
  moveYButton->setEnabled(hasModel);
  moveZButton->setEnabled(hasModel);
  rotateXButton->setEnabled(hasModel);
  rotateYButton->setEnabled(hasModel);
  rotateZButton->setEnabled(hasModel);
  scaleButton->setEnabled(hasModel);
  moveXEdit->setEnabled(hasModel);
  moveYEdit->setEnabled(hasModel);
  moveZEdit->setEnabled(hasModel);
  rotateXEdit->setEnabled(hasModel);
  rotateYEdit->setEnabled(hasModel);
  rotateZEdit->setEnabled(hasModel);
  scaleEdit->setEnabled(hasModel);

  // Виды
  frontViewButton->setEnabled(hasModel);
  backViewButton->setEnabled(hasModel);
  leftViewButton->setEnabled(hasModel);
  rightViewButton->setEnabled(hasModel);
  topViewButton->setEnabled(hasModel);
  bottomViewButton->setEnabled(hasModel);

  // Проекция / вершины
  projectionCombo->setEnabled(hasModel);
  projectionLabel->setEnabled(hasModel);
  vertexDisplayCombo->setEnabled(hasModel);
  vertexDisplayLabel->setEnabled(hasModel);

  // Настройки освещения
  lightingEnabledCheck->setEnabled(hasModel);
  twoSidedRenderingCheck->setEnabled(hasModel);
  lightTypeCombo->setEnabled(hasModel);
  lightTypeLabel->setEnabled(hasModel);
  lightPosLabel->setEnabled(hasModel);
  lightPosXSpin->setEnabled(hasModel);
  lightPosYSpin->setEnabled(hasModel);
  lightPosZSpin->setEnabled(hasModel);
  ambientColorButton->setEnabled(hasModel);
  diffuseColorButton->setEnabled(hasModel);
  specularColorButton->setEnabled(hasModel);
  matAmbientButton->setEnabled(hasModel);
  matDiffuseButton->setEnabled(hasModel);
  matSpecularButton->setEnabled(hasModel);
  matEmissionButton->setEnabled(hasModel);
  shininessLabel->setEnabled(hasModel);
  shininessSlider->setEnabled(hasModel);
  shininessValueLabel->setEnabled(hasModel);
  showNormalsCheck->setEnabled(hasModel);
  smoothNormalsCheck->setEnabled(hasModel);
  normalLengthSlider->setEnabled(hasModel);
  normalLengthValueLabel->setEnabled(hasModel);
  normalLengthLabel->setEnabled(hasModel);
  materialColorLabel->setEnabled(hasModel);
  lightColorLabel->setEnabled(hasModel);

  takeJpegButton->setEnabled(hasModel);
  takeJpgButton->setEnabled(hasModel);
  takeBmpButton->setEnabled(hasModel);
  takePngButton->setEnabled(hasModel);
  takeGifButton->setEnabled(hasModel);

  wireframeButton->setText(wireframeMode ? "Сплошная модель"
                                         : "Каркасная модель");
}

void View::keyPressEvent(QKeyEvent* event) {
  qDebug() << "GLWidget::keyPressEvent - Key:" << event->key()
           << "Text:" << event->text();
  if (!xModeTimer) {
    xModeTimer = new QTimer(this);
    xModeTimer->setSingleShot(true);
    xModeTimer->setInterval(1500);
    connect(xModeTimer, &QTimer::timeout, this,
            [this]() { xModeActive = false; });
  }

  if (!yModeTimer) {
    yModeTimer = new QTimer(this);
    yModeTimer->setSingleShot(true);
    yModeTimer->setInterval(1500);
    connect(yModeTimer, &QTimer::timeout, this,
            [this]() { yModeActive = false; });
  }

  if (!zModeTimer) {
    zModeTimer = new QTimer(this);
    zModeTimer->setSingleShot(true);
    zModeTimer->setInterval(1500);
    connect(zModeTimer, &QTimer::timeout, this,
            [this]() { zModeActive = false; });
  }

  if (!edgeModeTimer) {
    edgeModeTimer = new QTimer(this);
    edgeModeTimer->setSingleShot(true);
    edgeModeTimer->setInterval(1500);
    connect(edgeModeTimer, &QTimer::timeout, this,
            [this]() { edgeModeActive = false; });
  }

  if (!shininessModeTimer) {
    shininessModeTimer = new QTimer(this);
    shininessModeTimer->setSingleShot(true);
    shininessModeTimer->setInterval(1500);
    connect(shininessModeTimer, &QTimer::timeout, this,
            [this]() { shininessModeActive = false; });
  }

  if (!normalsModeTimer) {
    normalsModeTimer = new QTimer(this);
    normalsModeTimer->setSingleShot(true);
    normalsModeTimer->setInterval(1500);
    connect(normalsModeTimer, &QTimer::timeout, this,
            [this]() { normalsModeActive = false; });
  }

  if (!vertexModeTimer) {
    vertexModeTimer = new QTimer(this);
    vertexModeTimer->setSingleShot(true);
    vertexModeTimer->setInterval(1500);
    connect(vertexModeTimer, &QTimer::timeout, this,
            [this]() { vertexModeActive = false; });
  }

  if (event->key() == Qt::Key_X && !xModeActive && !yModeActive &&
      !zModeActive) {
    xModeActive = true;
    xModeTimer->start();
    setStatus(
        "Режим X активен. Нажмите L/R для перемещения, U/D для поворота, W/S "
        "для света");
    event->accept();
    return;
  }

  if (event->key() == Qt::Key_Y && !xModeActive && !yModeActive &&
      !zModeActive) {
    yModeActive = true;
    yModeTimer->start();
    setStatus(
        "Режим Y активен. Нажмите L/R для перемещения, U/D для поворота, W/S "
        "для света");
    event->accept();
    return;
  }

  if (event->key() == Qt::Key_Z && !xModeActive && !yModeActive &&
      !zModeActive) {
    zModeActive = true;
    zModeTimer->start();
    setStatus(
        "Режим Z активен. Нажмите L/R для перемещения, U/D для поворота, W/S "
        "для света");
    event->accept();
    return;
  }

  if (event->key() == Qt::Key_H && !shininessModeActive && !xModeActive &&
      !yModeActive && !zModeActive) {
    shininessModeActive = true;
    shininessModeTimer->start();
    setStatus(
        "Режим блеска активен. Нажмите Up/Down для изменения размера "
        "значения.");
    event->accept();
    return;
  }

  if (event->key() == Qt::Key_N && !normalsModeActive) {
    normalsModeActive = true;
    normalsModeTimer->start();
    setStatus(
        "Режим изменения длины нормалей активен. Нажмите Up/Down для "
        "изменения");
    event->accept();
    return;
  }

  if (event->key() == Qt::Key_E && !edgeModeActive) {
    edgeModeActive = true;
    edgeModeTimer->start();
    setStatus("Режим толщины рёбер активен. Нажмите Right/Left для изменения");
    event->accept();
    return;
  }

  if (event->key() == Qt::Key_V && !vertexModeActive) {
    vertexModeActive = true;
    vertexModeTimer->start();
    setStatus("Режим размера вершин активен. Нажмите Right/Left для изменения");
    event->accept();
    return;
  }

  if (event->key() == Qt::Key_Up) {
    emit increaseRotationSpeed();
    event->accept();
    return;
  }

  if (event->key() == Qt::Key_Down) {
    emit decreaseRotationSpeed();
    event->accept();
    return;
  }

  if (event->key() == Qt::Key_Space) {
    emit pauseRotationSpeed();
    event->accept();
    return;
  }

  if (xModeActive) {
    switch (event->key()) {
      case Qt::Key_L:  // X+L - переместить влево по X
        xModeActive = false;
        xModeTimer->stop();
        emit transformRequested(UserAction_t::MoveModel_X, -DEFAULT_MOVE_STEP);
        setStatus(QString("Модель перемещена влево по оси X на %1")
                      .arg(-DEFAULT_MOVE_STEP, 0, 'f', 2));
        event->accept();
        break;
      case Qt::Key_R:  // X+R - переместить вправо по X
        xModeActive = false;
        xModeTimer->stop();
        emit transformRequested(UserAction_t::MoveModel_X, DEFAULT_MOVE_STEP);
        setStatus(QString("Модель перемещена вправо по оси X на %1")
                      .arg(DEFAULT_MOVE_STEP, 0, 'f', 2));
        event->accept();
        break;
      case Qt::Key_U:  // X+U - повернуть вверх по X
        xModeActive = false;
        xModeTimer->stop();
        emit transformRequested(UserAction_t::RotateModel_X,
                                DEFAULT_ROTATE_STEP);
        setStatus(QString("Модель повернута вверх по оси X на %1")
                      .arg(DEFAULT_ROTATE_STEP, 0, 'f', 2));
        event->accept();
        break;
      case Qt::Key_D:  // X+D - повернуть вниз по X
        xModeActive = false;
        xModeTimer->stop();
        emit transformRequested(UserAction_t::RotateModel_X,
                                -DEFAULT_ROTATE_STEP);
        setStatus(QString("Модель повернута вниз по оси X на %1")
                      .arg(-DEFAULT_ROTATE_STEP, 0, 'f', 2));
        event->accept();
        break;
      case Qt::Key_W:  // X+W - переместить свет вперед по X
        xModeActive = false;
        xModeTimer->stop();
        {
          Light& light = glWidget->getLightingSystem().getMainLight();
          light.position.setX(light.position.x() + DEFAULT_LIGHT_STEP);
          lightPosXSpin->setValue(light.position.x());
          glWidget->update();
          setStatus(
              QString("Свет перемещен вперед по оси X на %1")
                  .arg(light.position.x() + DEFAULT_LIGHT_STEP, 0, 'f', 2));
        }
        event->accept();
        break;
      case Qt::Key_S:  // X+S - переместить свет назад по X
        xModeActive = false;
        xModeTimer->stop();
        {
          Light& light = glWidget->getLightingSystem().getMainLight();
          light.position.setX(light.position.x() - DEFAULT_LIGHT_STEP);
          lightPosXSpin->setValue(light.position.x());
          glWidget->update();
          setStatus(
              QString("Свет перемещен назад по оси X на %1")
                  .arg(light.position.x() - DEFAULT_LIGHT_STEP, 0, 'f', 2));
        }
        event->accept();
        break;
      default:
        xModeActive = false;
        xModeTimer->stop();
        setStatus("Режим X отменен");
        break;
    }
  }

  // Обработка команд в режиме Y
  if (yModeActive) {
    switch (event->key()) {
      case Qt::Key_L:  // Y+L - переместить вниз по Y
        yModeActive = false;
        yModeTimer->stop();
        emit transformRequested(UserAction_t::MoveModel_Y, -DEFAULT_MOVE_STEP);
        setStatus(QString("Модель перемещена вниз по оси Y на %1")
                      .arg(-DEFAULT_MOVE_STEP, 0, 'f', 2));
        event->accept();
        break;
      case Qt::Key_R:  // Y+R - переместить вверх по Y
        yModeActive = false;
        yModeTimer->stop();
        emit transformRequested(UserAction_t::MoveModel_Y, DEFAULT_MOVE_STEP);
        setStatus(QString("Модель перемещена вверх по оси Y на %1")
                      .arg(DEFAULT_MOVE_STEP, 0, 'f', 2));
        event->accept();
        break;
      case Qt::Key_U:  // Y+U - повернуть вверх по Y
        yModeActive = false;
        yModeTimer->stop();
        emit transformRequested(UserAction_t::RotateModel_Y,
                                DEFAULT_ROTATE_STEP);
        setStatus(QString("Модель повернута вверх по оси Y на %1")
                      .arg(DEFAULT_ROTATE_STEP, 0, 'f', 2));
        event->accept();
        break;
      case Qt::Key_D:  // Y+D - повернуть вниз по Y
        yModeActive = false;
        yModeTimer->stop();
        emit transformRequested(UserAction_t::RotateModel_Y,
                                -DEFAULT_ROTATE_STEP);
        setStatus(QString("Модель повернута вниз по оси Y на %1")
                      .arg(-DEFAULT_ROTATE_STEP, 0, 'f', 2));
        event->accept();
        break;
      case Qt::Key_W:  // Y+W - переместить свет вверх по Y
        yModeActive = false;
        yModeTimer->stop();
        {
          Light& light = glWidget->getLightingSystem().getMainLight();
          light.position.setY(light.position.y() + DEFAULT_LIGHT_STEP);
          lightPosYSpin->setValue(light.position.y());
          glWidget->update();
          setStatus(
              QString("Свет перемещен вверх по оси Y на %1")
                  .arg(light.position.y() + DEFAULT_LIGHT_STEP, 0, 'f', 2));
        }
        event->accept();
        break;
      case Qt::Key_S:  // Y+S - переместить свет вниз по Y
        yModeActive = false;
        yModeTimer->stop();
        {
          Light& light = glWidget->getLightingSystem().getMainLight();
          light.position.setY(light.position.y() - DEFAULT_LIGHT_STEP);
          lightPosYSpin->setValue(light.position.y());
          glWidget->update();
          setStatus(
              QString("Свет перемещен вниз по оси Y на %1")
                  .arg(light.position.y() - DEFAULT_LIGHT_STEP, 0, 'f', 2));
        }
        event->accept();
        break;
      default:
        yModeActive = false;
        yModeTimer->stop();
        setStatus("Режим Y отменен");
        break;
    }
  }

  // Обработка команд в режиме Z
  if (zModeActive) {
    switch (event->key()) {
      case Qt::Key_L:  // Z+L - переместить назад по Z
        zModeActive = false;
        zModeTimer->stop();
        emit transformRequested(UserAction_t::MoveModel_Z, -DEFAULT_MOVE_STEP);
        setStatus(QString("Модель перемещена назад по оси Z на %1")
                      .arg(-DEFAULT_MOVE_STEP, 0, 'f', 2));
        event->accept();
        break;
      case Qt::Key_R:  // Z+R - переместить вперед по Z
        zModeActive = false;
        zModeTimer->stop();
        emit transformRequested(UserAction_t::MoveModel_Z, DEFAULT_MOVE_STEP);
        setStatus(QString("Модель перемещена вперед по оси Z на %1")
                      .arg(DEFAULT_MOVE_STEP, 0, 'f', 2));
        event->accept();
        break;
      case Qt::Key_U:  // Z+U - повернуть вверх по Z
        zModeActive = false;
        zModeTimer->stop();
        emit transformRequested(UserAction_t::RotateModel_Z,
                                DEFAULT_ROTATE_STEP);
        setStatus(QString("Модель повернута вверх по оси Z на %1")
                      .arg(DEFAULT_ROTATE_STEP, 0, 'f', 2));
        event->accept();
        break;
      case Qt::Key_D:  // Z+D - повернуть вниз по Z
        zModeActive = false;
        zModeTimer->stop();
        emit transformRequested(UserAction_t::RotateModel_Z,
                                -DEFAULT_ROTATE_STEP);
        setStatus(QString("Модель повернута вниз по оси Z на %1")
                      .arg(-DEFAULT_ROTATE_STEP, 0, 'f', 2));
        event->accept();
        break;
      case Qt::Key_W:  // Z+W - переместить свет вперед по Z
        zModeActive = false;
        zModeTimer->stop();
        {
          Light& light = glWidget->getLightingSystem().getMainLight();
          light.position.setZ(light.position.z() + DEFAULT_LIGHT_STEP);
          lightPosZSpin->setValue(light.position.z());
          glWidget->update();
          setStatus(
              QString("Свет перемещен вперед по оси Z на %1")
                  .arg(light.position.z() + DEFAULT_LIGHT_STEP, 0, 'f', 2));
        }
        event->accept();
        break;
      case Qt::Key_S:  // Z+S - переместить свет назад по Z
        zModeActive = false;
        zModeTimer->stop();
        {
          Light& light = glWidget->getLightingSystem().getMainLight();
          light.position.setZ(light.position.z() - DEFAULT_LIGHT_STEP);
          lightPosZSpin->setValue(light.position.z());
          glWidget->update();
          setStatus(
              QString("Свет перемещен вниз по оси Z на %1")
                  .arg(light.position.z() - DEFAULT_LIGHT_STEP, 0, 'f', 2));
        }
        event->accept();
        break;
      default:
        zModeActive = false;
        zModeTimer->stop();
        setStatus("Режим Z отменен");
        break;
    }
  }

  if (shininessModeActive) {
    switch (event->key()) {
      case Qt::Key_Right:  // S+Right - увеличить значение блеска
        shininessModeActive = false;
        shininessModeTimer->stop();
        emit increaseShininess();
        event->accept();
        break;
      case Qt::Key_Left:  // S+Left - уменьшить значение блеска
        shininessModeActive = false;
        shininessModeTimer->stop();
        emit decreaseShininess();
        event->accept();
        break;
      default:
        shininessModeActive = false;
        shininessModeTimer->stop();
        setStatus("Режим блеска отключен");
        break;
    }
  }

  if (normalsModeActive) {
    switch (event->key()) {
      case Qt::Key_Right:  // N+Right - увеличить длину нормали
        normalsModeActive = false;
        normalsModeTimer->stop();
        emit increaseNormalLength();
        event->accept();
        break;
      case Qt::Key_Left:  // N+Left - уменьшить длину нормали
        normalsModeActive = false;
        normalsModeTimer->stop();
        emit decreaseNormalLength();
        event->accept();
        break;
      default:
        normalsModeActive = false;
        normalsModeTimer->stop();
        setStatus("Режим изменения длины нормали отключен");
        break;
    }
  }

  if (edgeModeActive) {
    switch (event->key()) {
      case Qt::Key_Right:  // E + Right для увеличения толщины рёбер
        edgeModeActive = false;
        edgeModeTimer->stop();
        emit increaseEdgeThickness();
        setStatus("Толщина рёбер увеличена...");
        event->accept();
        break;
      case Qt::Key_Left:  // E + Left для уменьшения толщины рёбер
        edgeModeActive = false;
        edgeModeTimer->stop();
        emit decreaseEdgeThickness();
        setStatus("Толщина рёбер уменьшена...");
        event->accept();
        break;
      default:
        edgeModeActive = false;
        edgeModeTimer->stop();
        setStatus("Режим толщины рёбер отменен");
        break;
    }
  }

  if (vertexModeActive) {
    switch (event->key()) {
      case Qt::Key_Right:  // E + Right для увеличения толщины рёбер
        vertexModeActive = false;
        vertexModeTimer->stop();
        emit increaseVertexSize();
        setStatus("Размер вершин увеличен...");
        event->accept();
        break;
      case Qt::Key_Left:  // E + Left для уменьшения толщины рёбер
        vertexModeActive = false;
        vertexModeTimer->stop();
        emit decreaseVertexSize();
        setStatus("Размер вершин уменьшен...");
        event->accept();
        break;
      default:
        vertexModeActive = false;
        vertexModeTimer->stop();
        setStatus("Режим размера вершин отменен");
        break;
    }
  }

  // Если ни один режим не активен, передаем событие дальше
  if (!xModeActive && !yModeActive && !zModeActive && !edgeModeActive &&
      !vertexModeActive && !shininessModeActive && !normalsModeActive) {
    QMainWindow::keyPressEvent(event);
  }
}

void View::setupKeyboardShortcuts() {
  QShortcut* undoShortcut = new QShortcut(QKeySequence("Ctrl+Z"), this);
  connect(undoShortcut, &QShortcut::activated, this, &View::undoRequested);

  QShortcut* redoShortcut = new QShortcut(QKeySequence("Ctrl+Y"), this);
  connect(redoShortcut, &QShortcut::activated, this, &View::redoRequested);

  QShortcut* frontViewShortcut = new QShortcut(QKeySequence("1"), this);
  connect(frontViewShortcut, &QShortcut::activated, this,
          [this]() { frontViewButton->click(); });

  QShortcut* backViewShortcut = new QShortcut(QKeySequence("2"), this);
  connect(backViewShortcut, &QShortcut::activated, this,
          [this]() { backViewButton->click(); });

  QShortcut* leftViewShortcut = new QShortcut(QKeySequence("3"), this);
  connect(leftViewShortcut, &QShortcut::activated, this,
          [this]() { leftViewButton->click(); });

  QShortcut* rightViewShortcut = new QShortcut(QKeySequence("4"), this);
  connect(rightViewShortcut, &QShortcut::activated, this,
          [this]() { rightViewButton->click(); });

  QShortcut* topViewShortcut = new QShortcut(QKeySequence("5"), this);
  connect(topViewShortcut, &QShortcut::activated, this,
          [this]() { topViewButton->click(); });

  QShortcut* bottomViewShortcut = new QShortcut(QKeySequence("6"), this);
  connect(bottomViewShortcut, &QShortcut::activated, this,
          [this]() { bottomViewButton->click(); });

  QShortcut* wireframeShortcut = new QShortcut(QKeySequence("Ctrl+W"), this);
  connect(wireframeShortcut, &QShortcut::activated, this,
          [this]() { wireframeButton->click(); });

  // === Комбинации выбора цветов ===
  QShortcut* backgroundColorShortcut =
      new QShortcut(QKeySequence("Alt+B"), this);
  connect(backgroundColorShortcut, &QShortcut::activated, this,
          [this]() { colorButton->click(); });

  QShortcut* vertexColorShortcut = new QShortcut(QKeySequence("Alt+V"), this);
  connect(vertexColorShortcut, &QShortcut::activated, this,
          [this]() { vertexColorButton->click(); });

  QShortcut* edgeColorShortcut = new QShortcut(QKeySequence("Alt+E"), this);
  connect(edgeColorShortcut, &QShortcut::activated, this,
          [this]() { edgeColorButton->click(); });

  QShortcut* ambientColorShortcut = new QShortcut(QKeySequence("Alt+A"), this);
  connect(ambientColorShortcut, &QShortcut::activated, this,
          [this]() { ambientColorButton->click(); });

  QShortcut* diffuseColorShortcut = new QShortcut(QKeySequence("Alt+D"), this);
  connect(diffuseColorShortcut, &QShortcut::activated, this,
          [this]() { diffuseColorButton->click(); });

  QShortcut* specularColorShortcut = new QShortcut(QKeySequence("Alt+S"), this);
  connect(specularColorShortcut, &QShortcut::activated, this,
          [this]() { specularColorButton->click(); });

  QShortcut* matAmbientColorShortcut =
      new QShortcut(QKeySequence("Ctrl+A"), this);
  connect(matAmbientColorShortcut, &QShortcut::activated, this,
          [this]() { matAmbientButton->click(); });

  QShortcut* matDiffuseColorShortcut =
      new QShortcut(QKeySequence("Ctrl+D"), this);
  connect(matDiffuseColorShortcut, &QShortcut::activated, this,
          [this]() { matDiffuseButton->click(); });

  QShortcut* matSpecularColorShortcut =
      new QShortcut(QKeySequence("Ctrl+S"), this);
  connect(matSpecularColorShortcut, &QShortcut::activated, this,
          [this]() { matSpecularButton->click(); });

  QShortcut* matEmissionColorShortcut =
      new QShortcut(QKeySequence("Ctrl+E"), this);
  connect(matEmissionColorShortcut, &QShortcut::activated, this,
          [this]() { matEmissionButton->click(); });

  QShortcut* resetShortcut = new QShortcut(QKeySequence("Ctrl+R"), this);
  connect(resetShortcut, &QShortcut::activated, this,
          [this]() { resetButton->click(); });

  QShortcut* deleteShortcut = new QShortcut(QKeySequence("Delete"), this);
  connect(deleteShortcut, &QShortcut::activated, this,
          [this]() { resetAllButton->click(); });

  // === Управление файлами ===
  QShortcut* openShortcut = new QShortcut(QKeySequence("Ctrl+O"), this);
  connect(openShortcut, &QShortcut::activated, this, &View::openFileRequested);

  QShortcut* exitShortcut = new QShortcut(QKeySequence("Ctrl+Q"), this);
  connect(exitShortcut, &QShortcut::activated, this, &QWidget::close);

  QShortcut* escShortcut = new QShortcut(QKeySequence("ESC"), this);
  connect(escShortcut, &QShortcut::activated, this, &QWidget::close);

  // === Экспорт ===
  QShortcut* saveShortcut = new QShortcut(QKeySequence("Ctrl+P"), this);
  connect(saveShortcut, &QShortcut::activated, this,
          [this]() { emit takeImageRequest("PNG"); });

  QShortcut* jpegShortcut = new QShortcut(QKeySequence("Ctrl+M"), this);
  connect(jpegShortcut, &QShortcut::activated, this,
          [this]() { emit takeImageRequest("JPEG"); });

  QShortcut* jpgShortcut = new QShortcut(QKeySequence("Ctrl+J"), this);
  connect(jpgShortcut, &QShortcut::activated, this,
          [this]() { emit takeImageRequest("JPG"); });

  QShortcut* bmpShortcut = new QShortcut(QKeySequence("Ctrl+B"), this);
  connect(bmpShortcut, &QShortcut::activated, this,
          [this]() { emit takeImageRequest("BMP"); });

  QShortcut* gifShortcut = new QShortcut(QKeySequence("Ctrl+G"), this);
  connect(gifShortcut, &QShortcut::activated, this, &View::recordGifRequest);

  // P - переключение типа проекции
  QShortcut* projectionShortcut = new QShortcut(QKeySequence("P"), this);
  connect(projectionShortcut, &QShortcut::activated, this,
          &View::toggleProjectionType);

  // V - переключение типа отображения вершин
  QShortcut* vertexDisplayShortcut =
      new QShortcut(QKeySequence("Ctrl+V"), this);
  connect(vertexDisplayShortcut, &QShortcut::activated, this,
          &View::toggleVertexDisplayType);

  // T - переключение типа линий
  QShortcut* lineTypeShortcut = new QShortcut(QKeySequence("T"), this);
  connect(lineTypeShortcut, &QShortcut::activated, this, &View::toggleLineType);

  // L - переключение типа света
  QShortcut* lightTypeShortcut = new QShortcut(QKeySequence("Shift+L"), this);
  connect(lightTypeShortcut, &QShortcut::activated, this,
          &View::toggleLightType);

  // L - переключение освещения
  QShortcut* lightingShortcut = new QShortcut(QKeySequence("Ctrl+L"), this);
  connect(lightingShortcut, &QShortcut::activated, this, [this]() {
    lightingEnabledCheck->setChecked(!lightingEnabledCheck->isChecked());
  });

  // Ctrl + T - переключение освещения
  QShortcut* twoSideRenderingShortcut =
      new QShortcut(QKeySequence("Ctrl+T"), this);
  connect(twoSideRenderingShortcut, &QShortcut::activated, this,
          &View::toggleRender);

  // N - переключение отображения нормалей
  QShortcut* normalsShortcut = new QShortcut(QKeySequence("Ctrl+N"), this);
  connect(normalsShortcut, &QShortcut::activated, this, &View::toggleNormals);

  // Shift+N - переключение сглаживания нормалей
  QShortcut* smoothNormalsShortcut =
      new QShortcut(QKeySequence("Shift+N"), this);
  connect(smoothNormalsShortcut, &QShortcut::activated, this,
          &View::toggleSmoothNormals);

  connect(this, &View::increaseVertexSize, glWidget,
          &GLWidget::increaseVertexSize);
  connect(this, &View::decreaseVertexSize, glWidget,
          &GLWidget::decreaseVertexSize);

  connect(this, &View::increaseEdgeThickness, glWidget,
          &GLWidget::increaseEdgeThickness);
  connect(this, &View::decreaseEdgeThickness, glWidget,
          &GLWidget::decreaseEdgeThickness);

  connect(this, &View::increaseRotationSpeed, glWidget,
          &GLWidget::increaseRotationSpeed);
  connect(this, &View::decreaseRotationSpeed, glWidget,
          &GLWidget::decreaseRotationSpeed);
  connect(this, &View::pauseRotationSpeed, glWidget,
          &GLWidget::pauseRotationSpeed);

  connect(this, &View::increaseShininess, glWidget,
          &GLWidget::increaseShininess);
  connect(this, &View::decreaseShininess, glWidget,
          &GLWidget::decreaseShininess);
  connect(this, &View::increaseNormalLength, glWidget,
          &GLWidget::increaseNormalLength);
  connect(this, &View::decreaseNormalLength, glWidget,
          &GLWidget::decreaseNormalLength);

  // === Настройки отображения ===
  QShortcut* fullscreenShortcut = new QShortcut(QKeySequence("Ctrl+F"), this);
  connect(fullscreenShortcut, &QShortcut::activated, this, [this]() {
    if (isFullScreen()) {
      showNormal();
    } else {
      showFullScreen();
    }
  });

  QShortcut* focusGLShortcut = new QShortcut(QKeySequence("Shift+F"), this);
  connect(focusGLShortcut, &QShortcut::activated, this, [this]() {
    glWidget->setFocus();
    wireframeButton->click();
  });

  QShortcut* axesShortcut = new QShortcut(QKeySequence("A"), this);
  connect(axesShortcut, &QShortcut::activated, this, [this]() {
    glWidget->setFocus();
    axesButton->click();
  });

  QShortcut* scalePlusShortcut = new QShortcut(QKeySequence("+"), this);
  connect(scalePlusShortcut, &QShortcut::activated, this, [this]() {
    emit transformRequested(UserAction_t::ScaleModel,
                            1.0f + DEFAULT_SCALE_STEP);
  });

  QShortcut* scaleMinusShortcut = new QShortcut(QKeySequence("-"), this);
  connect(scaleMinusShortcut, &QShortcut::activated, this, [this]() {
    emit transformRequested(UserAction_t::ScaleModel,
                            1.0f - DEFAULT_SCALE_STEP);
  });

  QShortcut* scaleEqualShortcut = new QShortcut(QKeySequence("0"), this);
  connect(scaleEqualShortcut, &QShortcut::activated, this, [this]() {
    emit transformRequested(UserAction_t::ScaleModel, 1.0f);
  });

  QShortcut* helpShortcut = new QShortcut(QKeySequence("Ctrl+H"), this);
  connect(helpShortcut, &QShortcut::activated, this, &View::showKeyboardHelp);

  QTimer* focusTimer = new QTimer(this);
  connect(focusTimer, &QTimer::timeout, this, [this]() {
    if (!hasFocus() && !glWidget->hasFocus() && !moveXEdit->hasFocus() &&
        !moveYEdit->hasFocus() && !moveZEdit->hasFocus() &&
        !rotateXEdit->hasFocus() && !rotateYEdit->hasFocus() &&
        !rotateZEdit->hasFocus() && !scaleEdit->hasFocus()) {
      setFocus();
    }
  });
  focusTimer->start(10000);
}

void View::setStatus(const QString& status) { statusLabel->setText(status); }

void View::setRotationTimeLabelText(const QString& text) {
  rotationTimeLabel->setText(text);
}

void View::setWireframeButtonText(const QString& text) {
  wireframeButton->setText(text);
}

bool View::eventFilter(QObject* obj, QEvent* event) {
  if (obj == glWidget) {
    if (event->type() == QEvent::Enter) {
    } else if (event->type() == QEvent::FocusOut) {
      qDebug() << "GLWidget lost focus";
      setFocus();
    } else if (event->type() == QEvent::MouseButtonPress) {
      glWidget->setFocus();
    }
  }
  return QMainWindow::eventFilter(obj, event);
}

void View::showKeyboardHelp() {
  KeyboardHelpDialog dialog(this);
  dialog.exec();
}

GLWidget* View::getGLWidget() const { return glWidget; }

void View::showGifProgress(int maxValue) {
  gifStatusLabel_->setVisible(true);
  gifProgressBar_->setVisible(true);
  gifProgressBar_->setRange(0, maxValue);
  gifProgressBar_->setValue(0);
}

void View::updateGifProgress(int value) { gifProgressBar_->setValue(value); }

void View::finishGifProgress() {
  gifStatusLabel_->setText("GIF готов!");
  QTimer::singleShot(2000, this, [this]() {
    gifStatusLabel_->setVisible(false);
    gifProgressBar_->setVisible(false);
  });
}

void View::toggleProjectionType() {
  currentProjectionIndex =
      (currentProjectionIndex + 1) % projectionCombo->count();
  projectionCombo->setCurrentIndex(currentProjectionIndex);

  ProjectionType type = static_cast<ProjectionType>(
      projectionCombo->itemData(currentProjectionIndex).toInt());
  QString typeName =
      (type == ProjectionType::PERSPECTIVE) ? "центральная" : "параллельная";
  setStatus(QString("Проекция: %1").arg(typeName));
}

void View::toggleVertexDisplayType() {
  currentVertexDisplayIndex =
      (currentVertexDisplayIndex + 1) % vertexDisplayCombo->count();
  vertexDisplayCombo->setCurrentIndex(currentVertexDisplayIndex);

  VertexDisplayType type = static_cast<VertexDisplayType>(
      vertexDisplayCombo->itemData(currentVertexDisplayIndex).toInt());
  QString typeName;
  switch (type) {
    case VertexDisplayType::NONE:
      typeName = "отсутствует";
      break;
    case VertexDisplayType::CIRCLE:
      typeName = "круг";
      break;
    case VertexDisplayType::SQUARE:
      typeName = "квадрат";
      break;
  }
  setStatus(QString("Отображение вершин: %1").arg(typeName));
}

void View::toggleLineType() {
  currentLineTypeIndex = (currentLineTypeIndex + 1) % lineTypeCombo->count();
  lineTypeCombo->setCurrentIndex(currentLineTypeIndex);

  QString typeName;
  switch (currentLineTypeIndex) {
    case 0:
      typeName = "сплошные";
      break;
    case 1:
      typeName = "пунктирные";
      break;
    case 2:
      typeName = "штрихпунктирные";
      break;
  }
  setStatus(QString("Тип линий: %1").arg(typeName));
}

void View::toggleLightType() {
  currentLightTypeIndex = (currentLightTypeIndex + 1) % lightTypeCombo->count();
  lightTypeCombo->setCurrentIndex(currentLightTypeIndex);

  QString typeName;
  switch (currentLightTypeIndex) {
    case 0:
      typeName = "направленный";
      break;
    case 1:
      typeName = "точечный";
      break;
    case 2:
      typeName = "прожектор";
      break;
  }
  setStatus(QString("Тип света: %1").arg(typeName));
}

void View::increaseVertexSize() {
  int currentValue = vertexSizeSlider->value();
  int newValue = qMin(vertexSizeSlider->maximum(), currentValue + 2);
  vertexSizeSlider->setValue(newValue);
  setStatus(QString("Размер вершин: %1").arg(newValue / 2.0f, 0, 'f', 1));
}

void View::decreaseVertexSize() {
  int currentValue = vertexSizeSlider->value();
  int newValue = qMax(vertexSizeSlider->minimum(), currentValue - 2);
  vertexSizeSlider->setValue(newValue);
  setStatus(QString("Размер вершин: %1").arg(newValue / 2.0f, 0, 'f', 1));
}

void View::increaseEdgeThickness() {
  int currentValue = edgeThicknessSlider->value();
  int newValue = qMin(edgeThicknessSlider->maximum(), currentValue + 1);
  edgeThicknessSlider->setValue(newValue);
  setStatus(QString("Толщина рёбер: %1").arg(newValue / 10.0f, 0, 'f', 1));
}

void View::decreaseEdgeThickness() {
  int currentValue = edgeThicknessSlider->value();
  int newValue = qMax(edgeThicknessSlider->minimum(), currentValue - 1);
  edgeThicknessSlider->setValue(newValue);
  setStatus(QString("Толщина рёбер: %1").arg(newValue / 10.0f, 0, 'f', 1));
}

void View::increaseRotationSpeed() {
  int currentValue = rotationSpeedSlider->value();
  int newValue = qMin(rotationSpeedSlider->maximum(), currentValue + 1);
  rotationSpeedSlider->setValue(newValue);
  setStatus(QString("Увеличение скорости: %1, с шагом: %2")
                .arg(newValue / 10.0f, 0, 'f', 1)
                .arg(SPEED_STEP));
}

void View::decreaseRotationSpeed() {
  int currentValue = rotationSpeedSlider->value();
  int newValue = qMax(rotationSpeedSlider->minimum(), currentValue - 1);
  rotationSpeedSlider->setValue(newValue);
  setStatus(QString("Уменьшение скорости: %1, с шагом: %2")
                .arg(newValue / 10.0f, 0, 'f', 1)
                .arg(-SPEED_STEP));
}

void View::pauseRotationSpeed() {
  int newValue = (glWidget->getRotationSpeed() > 0.0f) ? 0 : 10;
  rotationSpeedSlider->setValue(newValue);
  setStatus(
      QString("Замедление скорости: %1").arg(newValue / 10.0f, 0, 'f', 1));
}

void View::increaseShininess() {
  int currentValue = shininessSlider->value();
  int newValue = qMin(shininessSlider->maximum(), currentValue + 1);
  shininessSlider->setValue(newValue);
  shininessValueLabel->setText(QString::number(newValue));
  glWidget->increaseShininess();
  setStatus(QString("Блеск увеличен до %1").arg(newValue));
}

void View::decreaseShininess() {
  int currentValue = shininessSlider->value();
  int newValue = qMax(shininessSlider->minimum(), currentValue - 1);
  shininessSlider->setValue(newValue);
  shininessValueLabel->setText(QString::number(newValue));
  glWidget->decreaseShininess();
  setStatus(QString("Блеск уменьшен до %1").arg(newValue));
}

void View::increaseNormalLength() {
  int currentValue = normalLengthSlider->value();  // 1-50
  int newValue = qMin(normalLengthSlider->maximum(), currentValue + 1);
  normalLengthSlider->setValue(newValue);
  float realLength = newValue / 100.0f;
  normalLengthValueLabel->setText(QString::number(realLength, 'f', 2));
  glWidget->increaseNormalLength();
  setStatus(
      QString("Длина нормалей увеличена до %1").arg(realLength, 0, 'f', 2));
}

void View::decreaseNormalLength() {
  int currentValue = normalLengthSlider->value();
  int newValue = qMax(normalLengthSlider->minimum(), currentValue - 1);
  normalLengthSlider->setValue(newValue);
  float realLength = newValue / 100.0f;
  normalLengthValueLabel->setText(QString::number(realLength, 'f', 2));
  glWidget->decreaseNormalLength();
  setStatus(
      QString("Длина нормалей уменьшена до %1").arg(realLength, 0, 'f', 2));
}

void View::toggleNormals() {
  showNormalsCheck->setChecked(!showNormalsCheck->isChecked());
  setStatus(showNormalsCheck->isChecked() ? "Нормали включены"
                                          : "Нормали выключены");
}

void View::toggleRender() {
  twoSidedRenderingCheck->setChecked(!twoSidedRenderingCheck->isChecked());
  setStatus(twoSidedRenderingCheck->isChecked()
                ? "Режим двойного рендера включен"
                : "Режим двойного рендера выключен");
}

void View::toggleSmoothNormals() {
  smoothNormalsCheck->setChecked(!smoothNormalsCheck->isChecked());
  setStatus(smoothNormalsCheck->isChecked() ? "Сглаживание нормалей включено"
                                            : "Сглаживание нормалей выключено");
}

void View::closeEvent(QCloseEvent* event) {
  s21::UiSettings u;
  u.background = glWidget->getBackgroundColor();
  u.edgeColor = glWidget->getEdgeColor();
  u.vertexColor = glWidget->getVertexColor();
  u.edgeThickness = glWidget->getEdgeThickness();
  u.vertexSize = glWidget->getVertexSize();
  u.rotationSpeed = glWidget->getRotationSpeed();
  u.wireframe = glWidget->wireframeChosen();

  u.lineType = lineTypeCombo->currentData().toInt();
  u.projectionType = projectionCombo->currentData().toInt();
  u.vertexDisplayType = vertexDisplayCombo->currentData().toInt();

  u.lightingEnabled = glWidget->isLightingEnabled();
  u.twoSidedRendering = glWidget->isTwoSideRendering();
  u.lightType = glWidget->getLightType();
  u.lightPosition = glWidget->getLightPosition();
  u.lightDirection = glWidget->getLightDirection();
  u.lightAmbient = glWidget->getLightAmbient();
  u.lightDiffuse = glWidget->getLightDiffuse();
  u.lightSpecular = glWidget->getLightSpecular();
  u.lightConstant = glWidget->getLightConstant();
  u.lightLinear = glWidget->getLightLinear();
  u.lightQuadratic = glWidget->getLightQuadratic();
  u.lightCutOff = glWidget->getLightCutOff();
  u.lightOuterCutOff = glWidget->getLightOuterCutOff();

  u.materialAmbient = glWidget->getMaterialAmbient();
  u.materialDiffuse = glWidget->getMaterialDiffuse();
  u.materialSpecular = glWidget->getMaterialSpecular();
  u.materialShininess = glWidget->getMaterialShininess();

  u.smoothNormals = glWidget->isSmoothNormals();
  u.showNormals = glWidget->isShowNormals();
  u.normalLength = glWidget->getNormalLength();

  s21::SettingsStore::save(u);
  QMainWindow::closeEvent(event);
}

void View::resetAllSettings() {
  rotationSpeedSlider->setValue(10);
  edgeThicknessSlider->setValue(10);
  vertexSizeSlider->setValue(10);

  lineTypeCombo->setCurrentIndex(0);
  projectionCombo->setCurrentIndex(0);
  vertexDisplayCombo->setCurrentIndex(0);
  twoSidedRenderingCheck->setChecked(false);

  speedLabel->setText(QString("Скорость: %1").arg(1.0f, 0, 'f', 1));
  edgeThicknessLabel->setText(QString("Толщина: %1").arg(1.0f, 0, 'f', 1));
  vertexSizeLabel->setText(QString("Размер вершин: %1").arg(5.0f, 0, 'f', 1));

  s21::UiSettings u;
  u.background = QColor(255, 255, 255, 255);
  u.edgeColor = QVector3D(1.0f, 0.0f, 0.0f);
  u.vertexColor = QVector3D(0.0f, 0.0f, 1.0f);
  u.rotationSpeed = 1.0f;
  u.edgeThickness = 1.0f;
  u.vertexSize = 5.0f;
  u.lineType = static_cast<int>(LineType::SOLID);
  u.projectionType = static_cast<int>(ProjectionType::PERSPECTIVE);
  u.vertexDisplayType = static_cast<int>(VertexDisplayType::NONE);
  u.wireframe = false;

  u.lightingEnabled = true;
  u.twoSidedRendering = false;
  u.lightType = static_cast<int>(LightType::DIRECTIONAL);
  u.lightPosition = QVector3D(2.0f, 4.0f, 2.0f);
  u.lightDirection = QVector3D(-0.2f, -1.0f, -0.3f);
  u.lightAmbient = QColor::fromRgbF(0.2f, 0.2f, 0.2f);
  u.lightDiffuse = QColor::fromRgbF(0.8f, 0.8f, 0.8f);
  u.lightSpecular = QColor::fromRgbF(1.0f, 1.0f, 1.0f);
  u.lightConstant = 1.0f;
  u.lightLinear = 0.07f;
  u.lightQuadratic = 0.017f;
  u.lightCutOff = 12.5f;
  u.lightOuterCutOff = 17.5f;

  u.materialAmbient = QColor::fromRgbF(0.2f, 0.2f, 0.2f);
  u.materialDiffuse = QColor::fromRgbF(0.7f, 0.7f, 0.7f);
  u.materialSpecular = QColor::fromRgbF(0.5f, 0.5f, 0.5f);
  u.materialShininess = 32.0f;

  u.smoothNormals = true;
  u.showNormals = false;
  u.normalLength = 0.1f;

  glWidget->applySettings(u);
  s21::SettingsStore::save(u);

  setWireframeButtonText("Каркасная модель");
  updateControlsState();
  setStatus("Настройки сброшены к значениям по умолчанию");
}

void View::setAxesButtonText(bool on) {
  axesButton->setText(on ? "Оси: ВКЛ" : "Оси: ВЫКЛ");
}
