#ifndef CPP4_3DVIEWER_V2_0_GLWIDGET_GLWIDGET_H_
#define CPP4_3DVIEWER_V2_0_GLWIDGET_GLWIDGET_H_

/// \file
/// \brief OpenGL-виджет визуализации 3D-модели, осей и вспомогательных
///        элементов интерфейса (метки осей, точечные вершины, gif-запись).

#include <QColor>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QImage>
#include <QKeyEvent>
#include <QLabel>
#include <QMatrix4x4>
#include <QMouseEvent>
#include <QOpenGLBuffer>
#include <QOpenGLFunctions>
#include <QOpenGLShaderProgram>
#include <QOpenGLTexture>
#include <QOpenGLVertexArrayObject>
#include <QPainter>
#include <QPoint>
#include <QProgressBar>
#include <QSet>
#include <QThreadPool>
#include <QTimer>
#include <QVector3D>
#include <QVector>
#include <QWheelEvent>
#include <QtGlobal>
#include <QtOpenGLWidgets/QOpenGLWidget>
#include <cmath>

#include "../3rdparty/qgifimage/qgifimage.h"
#include "../constant_types.h"
#include "../facade.h"
#include "../objloader/objloader.h"
#include "../scope_timer/scope_timer.h"
#include "../settings_store/settings_store.h"

#ifndef slots
#define slots Q_SLOTS
#endif

namespace s21 {

class View;

/// \brief OpenGL-виджет: отвечает за буферы, шейдеры и прорисовку модели.
/// \sa Facade, View
class GLWidget : public QOpenGLWidget, protected QOpenGLFunctions {
  Q_OBJECT

 public:
  /// \brief Создать GL-виджет.
  explicit GLWidget(QWidget *parent = nullptr);
  /// \brief Виртуальный деструктор: корректно освобождает GL-ресурсы.
  ~GLWidget() override;

  /// \brief Привязать фасад (источник данных модели).
  void setFacade(const s21::Facade &facade);

  /// \brief Обновить вершинные/индексные буферы из текущей модели.
  void updateBuffers();
  /// \brief Считать модель из фасада и применить (пересчитать
  /// буферы/состояние).
  void updateModel();

  /// \brief Get методы (getters).
  QColor getBackgroundColor() const { return backgroundColor_; }
  QVector3D getEdgeColor() const { return edgeColor_; }
  float getEdgeThickness() const { return edgeThickness_; }
  QVector3D getVertexColor() const { return vertexColor_; }
  float getVertexSize() const { return vertexSize_; }
  float getRotationTime() const { return rotationTime_ / 1000.0f; }
  float getRotationSpeed() const { return rotationSpeed_; }
  float getMaterialShininess() const {
    return lightingSystem_.getMaterial().shininess;
  }
  float getNormalLength() const { return lightingSystem_.getNormalLength(); }
  int getVerticesCountClassic() const { return vertices_count_classic_; }
  int getVerticesCountTriangulate() const {
    return vertices_count_triangulate_;
  }
  int getFaceCount() const { return face_count_; }
  int getFaceCountClassic() const { return face_count_classic_; }
  int getEdgeCount() const { return edge_count_; }
  int getTrueEdgeCount() const { return edge_count_; }
  LineType getLineType() const { return lineType_; }
  ProjectionType getProjectionType() const { return projectionType_; }
  VertexDisplayType getVertexDisplayType() const { return vertexDisplayType_; }
  /// \brief Кол-во кадров в записываемом GIF.
  int getGifTotalFrames() const { return gifTotalFrames_; }
  size_t getTotalUniqueVertices() const { return vertices_count_classic_; }
  int getLightType() const {
    return static_cast<int>(lightingSystem_.getMainLight().type);
  }
  QVector3D getLightPosition() const {
    return lightingSystem_.getMainLight().position;
  }
  QVector3D getLightDirection() const {
    return lightingSystem_.getMainLight().direction;
  }
  QColor getLightAmbient() const {
    return lightingSystem_.getMainLight().getAmbientQColor();
  }
  QColor getLightDiffuse() const {
    return lightingSystem_.getMainLight().getDiffuseQColor();
  }
  QColor getLightSpecular() const {
    return lightingSystem_.getMainLight().getSpecularQColor();
  }
  float getLightConstant() const {
    return lightingSystem_.getMainLight().constant;
  }
  float getLightLinear() const { return lightingSystem_.getMainLight().linear; }
  float getLightQuadratic() const {
    return lightingSystem_.getMainLight().quadratic;
  }
  float getLightCutOff() const { return lightingSystem_.getMainLight().cutOff; }
  float getLightOuterCutOff() const {
    return lightingSystem_.getMainLight().outerCutOff;
  }
  QColor getMaterialAmbient() const {
    return lightingSystem_.getMaterial().getAmbientQColor();
  }
  QColor getMaterialDiffuse() const {
    return lightingSystem_.getMaterial().getDiffuseQColor();
  }
  QColor getMaterialSpecular() const {
    return lightingSystem_.getMaterial().getSpecularQColor();
  }
  LightingSystem &getLightingSystem() { return lightingSystem_; }
  const LightingSystem &getLightingSystem() const { return lightingSystem_; }
  QVector3D getCameraRotation() const { return cameraRotation_; }
  float getCameraDistance() const { return cameraDistance_; }
  ///@}

  /// \brief Set методы (setters).
  void setRotationSpeed(float speed) { rotationSpeed_ = speed; }
  void setCameraDistance(float distance) { cameraDistance_ = distance; }
  void setCurrentPath(const QString &filename);
  void setBackgroundColor(const QColor &color);
  void setEdgeColor(const QVector3D &color);
  void setVertexColor(const QVector3D &color);
  void setEdgeThickness(float thickness);
  void setVertexSize(float size);
  void setWireframeMode(bool enabled);
  void setLineType(LineType type);
  void setProjectionType(ProjectionType type);
  void setVertexDisplayType(VertexDisplayType type);
  void setViewFront();
  void setViewBack();
  void setViewLeft();
  void setViewRight();
  void setViewTop();
  void setViewBottom();
  void setTwoSidedRendering(bool enabled) {
    twoSidedRendering_ = enabled;
    update();
  }
  void setCameraRotation(const QVector3D &rotation) {
    cameraRotation_ = rotation;
    update();
  }

  /// \brief Check методы.

  bool isLightingEnabled() const { return lightingSystem_.isLightingEnabled(); }
  bool isSmoothNormals() const { return lightingSystem_.isSmoothNormals(); }
  bool isShowNormals() const { return lightingSystem_.isShowNormals(); }
  bool isTwoSideRendering() const { return twoSidedRendering_; }

  /// \brief Update методы (Increase/Decrease).
  void increaseEdgeThickness() {
    setEdgeThickness(edgeThickness_ + DEFAULT_EDGE_SIZE_STEP);
  }
  void decreaseEdgeThickness() {
    setEdgeThickness(
        qMax(DEFAULT_EDGE_SIZE_STEP, edgeThickness_ - DEFAULT_EDGE_SIZE_STEP));
  }
  void increaseVertexSize() {
    setVertexSize(vertexSize_ + DEFAULT_VERTEX_SIZE_STEP);
  }
  void decreaseVertexSize() {
    setVertexSize(
        qMax(DEFAULT_VERTEX_SIZE_STEP, vertexSize_ - DEFAULT_VERTEX_SIZE_STEP));
  }
  void increaseRotationSpeed() {
    setRotationSpeed(rotationSpeed_ + SPEED_STEP);
  }
  void decreaseRotationSpeed() {
    setRotationSpeed(qMax(0.0f, rotationSpeed_ - SPEED_STEP));
  }
  void pauseRotationSpeed() {
    float currentRotationSpeed = rotationSpeed_;
    rotationSpeed_ = (rotationSpeed_ > 0.0f) ? 0.0f : currentRotationSpeed;
    setRotationSpeed(rotationSpeed_);
  }
  void increaseShininess() {
    lightingSystem_.increaseShininess();
    updateLightingUniforms();
    update();
  }
  void decreaseShininess() {
    lightingSystem_.decreaseShininess();
    updateLightingUniforms();
    update();
  }
  void increaseNormalLength() {
    lightingSystem_.increaseNormalLength();
    update();
  }
  void decreaseNormalLength() {
    lightingSystem_.decreaseNormalLength();
    update();
  }

  /// \brief Сбросить камеру (дистанция/углы/таймер).
  void resetCamera();

  /// \name Состояния модели/режимов
  ///@{
  bool hasModel() const { return modelLoaded_; }
  bool hasMaterials() const { return hasMaterials_; }
  bool wireframeChosen() const { return wireframeMode_; }
  ///@}

  /// \name Подсчёт метрик модели
  ///@{
  void recalcVertexCountClassic();
  void recalcVertexCountTriangulate() {
    vertices_count_triangulate_ = model_.renderVertices.size() / 14;
  }
  void recalcFaceCount();
  void recalcFaceCountClassic();
  void recalcEdgeCount();
  void recalcTrueEdgeCount();
  void recalcAllModelMetrics();
  void invalidateModelMetrics();
  ///@}

  /// \brief Применить сохранённые настройки UI/рендеринга.
  void applySettings(const s21::UiSettings &u);

  /// \name Отображение осей
  ///@{
  bool isAxesVisible() const { return axesVisible_; }
  void setAxesVisible(bool v);
  void toggleAxes();
  ///@}

  void updateLightingUniforms();

 protected:
  /// \name Жизненный цикл OpenGL
  ///@{
  void initializeGL() override;
  void resizeGL(int w, int h) override;
  void paintGL() override;
  ///@}

  /// \name Обработчики ввода
  ///@{
  void mousePressEvent(QMouseEvent *event) override;
  void mouseMoveEvent(QMouseEvent *event) override;
  void mouseReleaseEvent(QMouseEvent *event) override;
  void wheelEvent(QWheelEvent *event) override;
  ///@}

 private:
  const s21::Facade *facade_ = nullptr;  ///< Источник модели (фасад).

  /// \name Вспомогательная инициализация/отрисовка
  ///@{
  ///< Setup методы.
  void setupShaders();
  void setupNormalShader();
  void setupBuffers();
  void setupAxes();
  void setupVertexShader();
  void setupTextLabels();
  void setupVertexPointShader();
  void setupOrigin();

  ///< Render методы.
  void renderNormals(const QMatrix4x4 &modelMatrix,
                     const QMatrix4x4 &viewMatrix,
                     const QMatrix4x4 &projectionMatrix);
  void renderAxes(const QMatrix4x4 &mvp);
  void renderVertexPoints(const QMatrix4x4 &mvp);
  void renderOrigin(const QMatrix4x4 &mvp);

  ///< Методы работы с текстурами.
  void loadTexture(const QString &texturePath);
  void clearTexture();

  ///< Get методы.
  QMatrix4x4 getProjectionMatrix() const;
  ///@}

  QOpenGLBuffer vbo;
  QOpenGLBuffer ibo;
  QOpenGLVertexArrayObject vao;
  QOpenGLShaderProgram *shaderProgram;
  QOpenGLTexture *texture = nullptr;
  QOpenGLTexture *textTextures[3] = {nullptr, nullptr, nullptr};

  QOpenGLShaderProgram *textShaderProgram;
  QOpenGLVertexArrayObject textVAO;
  QOpenGLBuffer textVBO;
  QOpenGLBuffer textIBO;

  QOpenGLShaderProgram *originShaderProgram;
  QOpenGLVertexArrayObject originVAO;
  QOpenGLBuffer originVBO;
  QOpenGLBuffer originIBO;

  QOpenGLBuffer axesVBO;
  QOpenGLBuffer axesIBO;
  QOpenGLVertexArrayObject axesVAO;
  QOpenGLShaderProgram *axesShaderProgram;

  QOpenGLShaderProgram *vertexShaderProgram;
  QOpenGLShaderProgram *vertexPointShaderProgram;
  QOpenGLVertexArrayObject vertexPointVAO;
  QOpenGLBuffer vertexPointVBO;

  ObjModel model_;
  bool modelLoaded_;
  bool hasMaterials_;
  bool isBackgroundCustomized_ = false;
  bool twoSidedRendering_ = false;
  QString currentModelPath_;

  float rotationAngle_;
  float rotationSpeed_;
  float cameraDistance_;
  float edgeThickness_;
  float vertexSize_;
  int validEdgeCount_ = 0;
  QVector3D cameraRotation_;

  bool mousePressed_;
  QPoint lastMousePos_;

  QTimer *animationTimer_;
  QTimer *rotationTimer_;
  int rotationTime_ = 0;
  QColor backgroundColor_;
  QVector3D edgeColor_;
  QVector3D vertexColor_;
  QString texturePath_;
  LineType lineType_;
  bool wireframeMode_;

  ProjectionType projectionType_;
  VertexDisplayType vertexDisplayType_;

  LightingSystem lightingSystem_;
  QOpenGLShaderProgram *normalShaderProgram;

  QVector<QImage> gifFrames_;
  const QSize gifSize_;
  int gifCurrentFrame_ = 0;
  int gifTotalFrames_ = 50;

  int vertices_count_classic_ = 0;
  int vertices_count_triangulate_ = 0;
  int face_count_ = 0;
  int face_count_classic_ = 0;
  int edge_count_ = 0;
  int true_edge_count_ = 0;

  bool axesVisible_ = false;

 public slots:
  /// \brief Сохранить скриншот кадра в формате \p format (JPEG/PNG/BMP/JPG).
  void takeJpeg(const QString &format);
  /// \brief Записать короткий GIF-ролик текущего рендера.
  void recordGif();

 signals:
  /// \brief Обновление времени вращения (для UI).
  void rotationTimeUpdated(float timeSeconds);

  /// \brief Запрос трансформации модели (например, по хоткеям).
  void transformRequested(UserAction_t action, float value = 0.0f);

  /// \brief Сигнал о вращении камеры (из событий мыши).
  void cameraRotated(const QVector3D &delta);

  /// \brief Сигнал об изменении дистанции камеры (из событий колеса).
  void cameraDistanceChanged(float delta);

  // void rotationSpeedChanged(int value);
  /// \brief Сообщение о результате сохранения (путь/ошибка).
  void saveStatus(const QString &message);
};

}  // namespace s21

#endif  // CPP4_3DVIEWER_V2_0_GLWIDGET_GLWIDGET_H_
