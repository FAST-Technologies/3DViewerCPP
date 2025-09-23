#include "glwidget.h"

#include "../constant_types.h"
#include "../settings_store/settings_store.h"
#include "../view/view.h"

using namespace s21;

static inline QImage flipVertical(const QImage& img) {
#if QT_VERSION >= QT_VERSION_CHECK(6, 9, 0)
  return img.flipped(Qt::Vertical);
#else
  return img.mirrored(false, /*vertical=*/true);
#endif
}

uint qHash(const QVector3D& key, uint seed = 0) {
  return qHash(qHash(key.x()) ^ qHash(key.y()) ^ qHash(key.z()), seed);
}

void GLWidget::applySettings(const s21::UiSettings& u) {
  setBackgroundColor(u.background);
  setEdgeColor(u.edgeColor);
  setVertexColor(u.vertexColor);
  setEdgeThickness(u.edgeThickness);
  setVertexSize(u.vertexSize);
  setLineType(static_cast<LineType>(u.lineType));
  setProjectionType(static_cast<ProjectionType>(u.projectionType));
  setVertexDisplayType(static_cast<VertexDisplayType>(u.vertexDisplayType));
  setWireframeMode(u.wireframe);
  setTwoSidedRendering(u.twoSidedRendering);
  rotationSpeed_ = u.rotationSpeed;
  LightingSystem& ls = lightingSystem_;
  if (u.lightingEnabled != ls.isLightingEnabled()) {
    ls.setLightingEnabled(u.lightingEnabled);
  }
  ls.getMainLight().type = static_cast<LightType>(u.lightType);
  ls.getMainLight().position = u.lightPosition;
  ls.getMainLight().direction = u.lightDirection;
  ls.getMainLight().setAmbientColor(u.lightAmbient);
  ls.getMainLight().setDiffuseColor(u.lightDiffuse);
  ls.getMainLight().setSpecularColor(u.lightSpecular);
  ls.getMainLight().constant = u.lightConstant;
  ls.getMainLight().linear = u.lightLinear;
  ls.getMainLight().quadratic = u.lightQuadratic;
  ls.getMainLight().cutOff = u.lightCutOff;
  ls.getMainLight().outerCutOff = u.lightOuterCutOff;
  ls.getMaterial().setAmbientColor(u.materialAmbient);
  ls.getMaterial().setDiffuseColor(u.materialDiffuse);
  ls.getMaterial().setSpecularColor(u.materialSpecular);
  ls.getMaterial().shininess = u.materialShininess;
  ls.setSmoothNormals(u.smoothNormals);
  ls.setShowNormals(u.showNormals);
  ls.setNormalLength(u.normalLength);
  update();
}

/// == Конструктор и деструктор ==

GLWidget::GLWidget(QWidget* parent)
    : QOpenGLWidget(parent),
      facade_(nullptr),
      vbo(QOpenGLBuffer::VertexBuffer),
      ibo(QOpenGLBuffer::IndexBuffer),
      vao(),
      shaderProgram(nullptr),
      texture(nullptr),
      modelLoaded_(false),
      hasMaterials_(false),
      currentModelPath_(""),
      rotationAngle_(0.0f),
      rotationSpeed_(1.0f),
      cameraDistance_(5.0f),
      edgeThickness_(1.0f),
      vertexSize_(5.0f),
      cameraRotation_(0, 0, 0),
      mousePressed_(false),
      backgroundColor_(1.0f, 1.0f, 1.0f, 1.0f),
      edgeColor_(1.0f, 0.0f, 0.0f),
      vertexColor_(0.0f, 0.0f, 1.0f),
      lineType_(LineType::SOLID),
      wireframeMode_(false),
      projectionType_(ProjectionType::PERSPECTIVE),
      vertexDisplayType_(VertexDisplayType::NONE),
      gifSize_(640, 480) {
  animationTimer_ = new QTimer(this);
  connect(animationTimer_, &QTimer::timeout, this,
          QOverload<>::of(&GLWidget::update));
  animationTimer_->start(16);

  rotationTimer_ = new QTimer(this);
  connect(rotationTimer_, &QTimer::timeout, this, [this]() {
    rotationTime_ += 16;
    emit rotationTimeUpdated(rotationTime_ / 1000.0f);
  });
  rotationTimer_->start(16);
  setFocusPolicy(Qt::StrongFocus);
  setAttribute(Qt::WA_KeyCompression, false);

  qDebug() << "GLWidget constructor completed";
}

GLWidget::~GLWidget() {
  qDebug() << "GLWidget destructor called";
  makeCurrent();
  if (vao.isCreated()) vao.destroy();
  if (vbo.isCreated()) vbo.destroy();
  if (ibo.isCreated()) ibo.destroy();

  if (axesVAO.isCreated()) axesVAO.destroy();
  if (axesVBO.isCreated()) axesVBO.destroy();
  if (axesIBO.isCreated()) axesIBO.destroy();

  if (originVAO.isCreated()) originVAO.destroy();
  if (originVBO.isCreated()) originVBO.destroy();
  if (originIBO.isCreated()) originIBO.destroy();

  delete shaderProgram;
  delete axesShaderProgram;
  delete vertexShaderProgram;
  delete normalShaderProgram;
  delete textShaderProgram;
  delete originShaderProgram;
  clearTexture();
  for (int i = 0; i < 3; ++i) {
    delete textTextures[i];
    textTextures[i] = nullptr;
  }
  doneCurrent();
  qDebug() << "GLWidget destructor completed";
}

/// == События мыши ==

void GLWidget::mousePressEvent(QMouseEvent* event) {
  if (event->button() == Qt::LeftButton) {
    mousePressed_ = true;
    lastMousePos_ = event->pos();
  }
}

void GLWidget::mouseMoveEvent(QMouseEvent* event) {
  if (mousePressed_) {
    QPoint delta = event->pos() - lastMousePos_;
    QVector3D rotationDelta(delta.y() * 0.5f, delta.x() * 0.5f, 0.0f);
    emit cameraRotated(rotationDelta);
    lastMousePos_ = event->pos();
  }
}

void GLWidget::mouseReleaseEvent(QMouseEvent* event) {
  if (event->button() == Qt::LeftButton) {
    mousePressed_ = false;
  }
}

void GLWidget::wheelEvent(QWheelEvent* event) {
  float delta = event->angleDelta().y() / 120.0f;
  emit cameraDistanceChanged(-delta * 0.5f);
}

/// == Методы для работы с изображениями ==

void GLWidget::takeJpeg(const QString& format) {
  QString relative_path = "./records/" + format.toLower();
  QString absolute_path = QDir(relative_path).absolutePath();

  QDir dir;
  if (!dir.exists(absolute_path)) dir.mkpath(absolute_path);

  QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss");
  QString filePath =
      absolute_path + "/snapshot_" + timestamp + "." + format.toLower();

  QImage screenshot = this->grabFramebuffer();
  QThreadPool::globalInstance()->start([this, screenshot, filePath,
                                        fmt = format.toUpper()]() {
    const bool success = screenshot.save(filePath, fmt.toUtf8().constData());
    if (!success) {
      qDebug() << "Error save" << fmt << "in:" << filePath;
    } else {
      qDebug() << fmt << "saved in:" << filePath;
    }
    const QString message =
                success ? QString("Файл с расширением %1 сохранён в: %2").arg(fmt).arg(filePath)
                        : QString("Ошибка сохранения %1 в: %2").arg(fmt).arg(filePath);
    emit saveStatus(message);
  });
}

void GLWidget::recordGif() {
  qDebug() << "recordGif called.";
  auto view = qobject_cast<View*>(this->window());
  if (!view) return;
  qDebug() << "recordGif work.";

  QString relative_path = "./records/gif";
  QString absolute_path = QDir(relative_path).absolutePath();
  QDir dir;
  if (!dir.exists(absolute_path)) dir.mkpath(absolute_path);

  QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss");
  QString filePath = absolute_path + "/animation_" + timestamp + ".gif";

  gifFrames_.clear();
  gifCurrentFrame_ = 0;

  view->showGifProgress(gifTotalFrames_);

  QTimer* timer = new QTimer(this);

  connect(timer, &QTimer::timeout, this, [this, filePath, timer, view]() {
    QImage frame = this->grabFramebuffer();

    frame = frame.scaled(gifSize_, Qt::KeepAspectRatioByExpanding,
                         Qt::SmoothTransformation);
    int x = (frame.width() - gifSize_.width()) / 2;
    int y = (frame.height() - gifSize_.height()) / 2;
    frame = frame.copy(x, y, gifSize_.width(), gifSize_.height());
    frame = frame.convertToFormat(QImage::Format_RGB888);

    gifFrames_.push_back(frame);
    view->updateGifProgress(gifCurrentFrame_ + 1);

    if (++gifCurrentFrame_ >= gifTotalFrames_) {
      timer->stop();

      QVector<QImage> framesCopy = gifFrames_;
      QSize gifSizeCopy = gifSize_;
      View* viewPtr = view;

      QThreadPool::globalInstance()->start(
          [this, framesCopy, gifSizeCopy, filePath, viewPtr]() {
            QGifImage gif(gifSizeCopy);
            gif.setDefaultDelay(100);
            for (const QImage& f : framesCopy) gif.addFrame(f);

            const bool success = gif.save(filePath);
            const QString message =
                success ? QString("GIF сохранён в: %1").arg(filePath)
                        : QString("Ошибка сохранения GIF в: %1").arg(filePath);

            emit saveStatus(message);
            QMetaObject::invokeMethod(
                viewPtr, [viewPtr]() { viewPtr->finishGifProgress(); },
                Qt::QueuedConnection);
            qDebug() << "GIF saved in:" << filePath;
          });

      timer->deleteLater();
    }
  });
  timer->start(100);
}

void GLWidget::toggleAxes() { setAxesVisible(!axesVisible_); }

/// == Методы вычисления метрик ==

void GLWidget::invalidateModelMetrics() {
  vertices_count_classic_ = 0;
  face_count_ = 0;
  face_count_classic_ = 0;
  edge_count_ = 0;
  true_edge_count_ = 0;
}

void GLWidget::recalcVertexCountClassic() {
  if (!modelLoaded_ || model_.vertices.isEmpty()) {
    vertices_count_classic_ = 0;
    return;
  }
  const qsizetype n = model_.vertices.size();
  QSet<QVector3D> uniqueVertices;
  uniqueVertices.reserve(static_cast<int>(n));
  const QVector<QVector3D>& verts = model_.vertices;
  for (int i = 0; i < n; ++i) uniqueVertices.insert(verts[i]);
  vertices_count_classic_ = uniqueVertices.size();
}

void GLWidget::recalcFaceCountClassic() {
  if (!modelLoaded_) {
    face_count_classic_ = 0;
    return;
  }
  QVector<GeometryAnalyzer::TrueFace> trueFaces =
      GeometryAnalyzer::analyzeFaces(model_);
  face_count_classic_ = trueFaces.size();
}

void GLWidget::recalcTrueEdgeCount() {
  if (!modelLoaded_ || model_.faces.isEmpty()) {
    true_edge_count_ = 0;
    return;
  }
  QSet<QPair<size_t, size_t>> uniqueOriginalEdges;
  uniqueOriginalEdges.reserve(model_.edges.size());
  for (const Edge& edge : model_.edges) {
    QPair<size_t, size_t> edgePair = qMakePair(
        qMin(edge.p1_index, edge.p2_index), qMax(edge.p1_index, edge.p2_index));
    uniqueOriginalEdges.insert(edgePair);
  }
  true_edge_count_ = uniqueOriginalEdges.size();
}

void GLWidget::recalcFaceCount() {
  if (!modelLoaded_) {
    face_count_ = 0;
    return;
  }
  face_count_ = static_cast<int>(model_.faces.size());
}

void GLWidget::recalcEdgeCount() {
  if (!modelLoaded_ || model_.faces.isEmpty()) {
    edge_count_ = 0;
    return;
  }
  QSet<QPair<size_t, size_t>> uniqueTriangulatedEdges;
  uniqueTriangulatedEdges.reserve(model_.faces.size() * 3);
  for (const Face& face : model_.faces) {
    for (int j = 0; j < 3; ++j) {
      size_t v1 = face.vertexIndex[j];
      size_t v2 = face.vertexIndex[(j + 1) % 3];
      if (v1 != static_cast<size_t>(-1) && v2 != static_cast<size_t>(-1)) {
        QPair<size_t, size_t> e = qMakePair(qMin(v1, v2), qMax(v1, v2));
        uniqueTriangulatedEdges.insert(e);
      }
    }
  }
  edge_count_ = uniqueTriangulatedEdges.size();
}

void GLWidget::recalcAllModelMetrics() {
  {
    SCOPE_TIMER("GLWidget::recalcVertexCountClassic");
    recalcVertexCountClassic();
  }
  {
    SCOPE_TIMER("GLWidget::recalcVertexCountTriangulate");
    recalcVertexCountTriangulate();
  }
  {
    SCOPE_TIMER("GLWidget::recalcFaceCount");
    recalcFaceCount();
  }
  {
    SCOPE_TIMER("GLWidget::recalcFaceCountClassic");
    recalcFaceCountClassic();
  }
  {
    SCOPE_TIMER("GLWidget::recalcEdgeCount");
    recalcEdgeCount();
  }
  {
    SCOPE_TIMER("GLWidget::recalcTrueEdgeCount");
    recalcTrueEdgeCount();
  }
}

/// == Getters of GLWidget (Базовые в glwidget.h)

void GLWidget::loadTexture(const QString& texturePath) {
  clearTexture();
  qDebug() << "Loading texture from:" << texturePath;
  QFile file(texturePath);
  if (file.exists()) {
    if (!texture) {
      texture = new QOpenGLTexture(QImage());
    }
    QImage img(texturePath);
    if (!img.isNull()) {
      texture->destroy();
      texture->setData(flipVertical(img));
      texture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
      texture->setMagnificationFilter(QOpenGLTexture::Linear);
      texture->setWrapMode(QOpenGLTexture::Repeat);
      texturePath_ = texturePath;
      qDebug() << "Texture loaded successfully, size:" << img.size();
    } else {
      qDebug() << "Failed to load image from" << texturePath;
      clearTexture();
    }
  } else {
    qDebug() << "Texture file not found:" << texturePath;
    clearTexture();
  }
}

QMatrix4x4 GLWidget::getProjectionMatrix() const {
  QMatrix4x4 projection;
  float aspectRatio = (float)width() / height();
  if (projectionType_ == ProjectionType::PERSPECTIVE) {
    projection.perspective(45.0f, aspectRatio, 0.1f, 100.0f);
  } else {
    float size = cameraDistance_ * 0.5f;
    projection.ortho(-size * aspectRatio, size * aspectRatio, -size, size, 0.1f,
                     100.0f);
  }
  return projection;
}

/// == Setters of GLWidget (Базовые в glwidget.h)

void GLWidget::setFacade(const s21::Facade& facade) {
  facade_ = &facade;
  const ObjModel& model = facade_->getObjModel();
  if (!model.modelName.isEmpty()) {
  }
  updateModel();
}
void GLWidget::setProjectionType(ProjectionType type) {
  projectionType_ = type;
  update();
}
void GLWidget::setVertexDisplayType(VertexDisplayType type) {
  vertexDisplayType_ = type;
  update();
}
void GLWidget::setViewFront() {
  cameraRotation_ = QVector3D(0, 0, 0);
  update();
}
void GLWidget::setViewBack() {
  cameraRotation_ = QVector3D(0, 180, 0);
  update();
}
void GLWidget::setViewLeft() {
  cameraRotation_ = QVector3D(0, 90, 0);
  update();
}
void GLWidget::setViewRight() {
  cameraRotation_ = QVector3D(0, -90, 0);
  update();
}
void GLWidget::setViewTop() {
  cameraRotation_ = QVector3D(90, 0, 0);
  update();
}
void GLWidget::setViewBottom() {
  cameraRotation_ = QVector3D(-90, 0, 0);
  update();
}
void GLWidget::setLineType(LineType type) {
  lineType_ = type;
  update();
}
void GLWidget::setAxesVisible(bool v) {
  axesVisible_ = v;
  update();
}
void GLWidget::setEdgeColor(const QVector3D& color) {
  qDebug() << "edgeColor set to" << color;
  edgeColor_ = color;
  update();
}
void GLWidget::setVertexColor(const QVector3D& color) {
  vertexColor_ = color;
  update();
}
void GLWidget::setEdgeThickness(float thickness) {
  edgeThickness_ = thickness;
  update();
}
void GLWidget::setVertexSize(float size) {
  vertexSize_ = size;
  update();
}
void GLWidget::setWireframeMode(bool enabled) {
  wireframeMode_ = enabled;
  qDebug() << "Wireframe mode set to:" << wireframeMode_;
  update();
}
void GLWidget::setCurrentPath(const QString& filename) {
  currentModelPath_ = filename;
}
void GLWidget::setBackgroundColor(const QColor& color) {
  backgroundColor_.setRedF(color.redF());
  backgroundColor_.setGreenF(color.greenF());
  backgroundColor_.setBlueF(color.blueF());
  backgroundColor_.setAlphaF(color.alphaF());
  if (!isBackgroundCustomized_ &&
      (color.redF() != 1.0f || color.greenF() != 1.0f ||
       color.blueF() != 1.0f)) {
    isBackgroundCustomized_ = true;
  }
  update();
}

/// == Ресетеры ==

void GLWidget::clearTexture() {
  if (texture) {
    delete texture;
    texture = nullptr;
    texturePath_.clear();
    qDebug() << "Texture cleared";
  }
}

void GLWidget::resetCamera() {
  cameraDistance_ = 5.0f;
  cameraRotation_ = QVector3D(0, 0, 0);
  rotationAngle_ = 0.0f;
  rotationTime_ = 0;
  qDebug() << "Camera was reset";
}

/// == Setup методы ==

void GLWidget::setupShaders() {
  qDebug() << "Setting up shaders...";

  shaderProgram = new QOpenGLShaderProgram(this);

  constexpr const char* advancedVertexShader =
      "#version 330 core\n"
      "layout(location = 0) in vec3 position;\n"
      "layout(location = 1) in vec2 texCoord;\n"
      "layout(location = 2) in vec3 normal;\n"
      "layout(location = 3) in vec3 materialColor;\n"
      "layout(location = 4) in vec3 bary;\n"
      "\n"
      "uniform mat4 modelMatrix;\n"
      "uniform mat4 viewMatrix;\n"
      "uniform mat4 projectionMatrix;\n"
      "uniform mat3 normalMatrix;\n"
      "\n"
      "out vec3 FragPos;\n"
      "out vec3 Normal;\n"
      "out vec2 TexCoords;\n"
      "out vec3 MaterialColor;\n"
      "out vec3 vBary;\n"
      "\n"
      "void main() {\n"
      "    FragPos = vec3(modelMatrix * vec4(position, 1.0));\n"
      "    Normal = normalMatrix * normal;\n"
      "    TexCoords = texCoord;\n"
      "    MaterialColor = materialColor;\n"
      "    vBary = bary;\n"
      "    \n"
      "    gl_Position = projectionMatrix * viewMatrix * vec4(FragPos, 1.0);\n"
      "}\n";

  const char* advancedFragmentShader =
      "#version 330 core\n"
      "in vec3 FragPos;\n"
      "in vec3 Normal;\n"
      "in vec2 TexCoords;\n"
      "in vec3 MaterialColor;\n"
      "in vec3 vBary;\n"
      "\n"
      "out vec4 FragColor;\n"
      "\n"
      "// Структура света\n"
      "struct Light {\n"
      "    int type; // 0-направленный, 1-точечный, 2-прожектор\n"
      "    vec3 position;\n"
      "    vec3 direction;\n"
      "    \n"
      "    vec3 ambient;\n"
      "    vec3 diffuse;\n"
      "    vec3 specular;\n"
      "    \n"
      "    float constant;\n"
      "    float linear;\n"
      "    float quadratic;\n"
      "    \n"
      "    float cutOff;\n"
      "    float outerCutOff;\n"
      "};\n"
      "\n"
      "// Структура материала\n"
      "struct Material {\n"
      "    vec3 ambient;\n"
      "    vec3 diffuse;\n"
      "    vec3 specular;\n"
      "    vec3 emission;\n"
      "    float shininess;\n"
      "};\n"
      "\n"
      "uniform Light light;\n"
      "uniform Material material;\n"
      "uniform vec3 viewPos;\n"
      "\n"
      "uniform bool lightingEnabled;\n"
      "uniform bool wireframeMode;\n"
      "uniform bool useTexture;\n"
      "uniform sampler2D textureSampler;\n"
      "\n"
      "// Для wireframe режима\n"
      "uniform vec3 edgeColor;\n"
      "uniform int lineType;\n"
      "uniform bool isHiddenLine;\n"
      "uniform vec2 viewportSize;\n"
      "\n"
      "vec3 CalcDirLight(Light light, vec3 normal, vec3 viewDir, vec3 "
      "matColor) {\n"
      "    vec3 lightDir = normalize(-light.direction);\n"
      "    \n"
      "    // Диффузное освещение\n"
      "    float diff = max(dot(normal, lightDir), 0.0);\n"
      "    \n"
      "    // Блик\n"
      "    vec3 reflectDir = reflect(-lightDir, normal);\n"
      "    float spec = pow(max(dot(viewDir, reflectDir), 0.0), "
      "max(material.shininess, 1.0));\n"
      "    \n"
      "    vec3 ambient = light.ambient * material.ambient * matColor;\n"
      "    vec3 diffuse = light.diffuse * diff * material.diffuse * matColor;\n"
      "    vec3 specular = light.specular * spec * material.specular;\n"
      "    \n"
      "    return (ambient + diffuse + specular + material.emission);\n"
      "}\n"
      "\n"
      "vec3 CalcPointLight(Light light, vec3 normal, vec3 fragPos, vec3 "
      "viewDir, vec3 matColor) {\n"
      "    vec3 lightDir = normalize(light.position - fragPos);\n"
      "    \n"
      "    // Диффузное освещение\n"
      "    float diff = max(dot(normal, lightDir), 0.0);\n"
      "    \n"
      "    // Блик\n"
      "    vec3 reflectDir = reflect(-lightDir, normal);\n"
      "    float spec = pow(max(dot(viewDir, reflectDir), 0.0), "
      "max(material.shininess, 1.0));\n"
      "    \n"
      "    // Затухание\n"
      "    float distance = length(light.position - fragPos);\n"
      "    float attenuation = 1.0 / (light.constant + light.linear * distance "
      "+ light.quadratic * (distance * distance));\n"
      "    \n"
      "    vec3 ambient = light.ambient * material.ambient * matColor;\n"
      "    vec3 diffuse = light.diffuse * diff * material.diffuse * matColor;\n"
      "    vec3 specular = light.specular * spec * material.specular;\n"
      "    \n"
      "    ambient *= attenuation;\n"
      "    diffuse *= attenuation;\n"
      "    specular *= attenuation;\n"
      "    \n"
      "    return (ambient + diffuse + specular + material.emission);\n"
      "}\n"
      "\n"
      "void main() {\n"
      "    if (wireframeMode) {\n"
      "        bool shouldDiscard = false;\n"
      "        if (lineType == 1 || (lineType == 0 && isHiddenLine)) {\n"
      "            vec2 normalizedCoord = gl_FragCoord.xy / viewportSize;\n"
      "            float coord = (normalizedCoord.x + normalizedCoord.y) * "
      "viewportSize.x * 0.1;\n"
      "            float pattern = mod(coord, 10.0);\n"
      "            if (pattern > 5.0) shouldDiscard = true;\n"
      "        } else if (lineType == 2) {\n"
      "            vec2 normalizedCoord = gl_FragCoord.xy / viewportSize;\n"
      "            float coord = (normalizedCoord.x + normalizedCoord.y) * "
      "viewportSize.x * 0.05;\n"
      "            float pattern = mod(coord, 20.0);\n"
      "            if ((pattern > 8.0 && pattern < 12.0) || (pattern > 14.0 && "
      "pattern < 16.0) || pattern > 18.0) {\n"
      "                shouldDiscard = true;\n"
      "            }\n"
      "        }\n"
      "        \n"
      "        if (shouldDiscard) {\n"
      "            discard;\n"
      "        } else {\n"
      "            vec3 color = edgeColor;\n"
      "            if (isHiddenLine) color *= 0.5;\n"
      "            FragColor = vec4(color, 1.0);\n"
      "        }\n"
      "        return;\n"
      "    }\n"
      "\n"
      "    // Обеспечиваем корректные значения по умолчанию\n"
      "    vec3 norm = length(Normal) > 0.001 ? normalize(Normal) : vec3(0.0, "
      "0.0, 1.0);\n"
      "    vec3 viewDir = normalize(viewPos - FragPos);\n"
      "    \n"
      "    vec3 matColor = MaterialColor;\n"
      "    if (useTexture) {\n"
      "        vec4 texColor = texture(textureSampler, TexCoords);\n"
      "        if (texColor.a < 0.1) discard;\n"
      "        matColor *= texColor.rgb;\n"
      "    }\n"
      "    \n"
      "    vec3 result;\n"
      "    if (lightingEnabled) {\n"
      "        if (light.type == 0) {\n"
      "            result = CalcDirLight(light, norm, viewDir, matColor);\n"
      "        } else if (light.type == 1) {\n"
      "            result = CalcPointLight(light, norm, FragPos, viewDir, "
      "matColor);\n"
      "        } else {\n"
      "            // Для прожектора используем точечный свет как основу\n"
      "            result = CalcPointLight(light, norm, FragPos, viewDir, "
      "matColor);\n"
      "        }\n"
      "        \n"
      "        // Ограничиваем результат чтобы избежать переяркости\n"
      "        result = clamp(result, 0.0, 2.0);\n"
      "    } else {\n"
      "        // Простое освещение без материалов (как в старом шейдере)\n"
      "        vec3 lightDir = normalize(-light.direction);\n"
      "        float diff = max(dot(norm, lightDir), 0.0);\n"
      "        vec3 ambient = 0.3 * vec3(0.8, 0.8, 0.8);\n"
      "        vec3 diffuse = diff * vec3(0.8, 0.8, 0.8);\n"
      "        result = (ambient + diffuse) * matColor;\n"
      "    }\n"
      "    \n"
      "    // Убеждаемся что результат не черный\n"
      "    if (length(result) < 0.01) {\n"
      "        result = matColor * 0.5; // Минимальная видимость\n"
      "    }\n"
      "    \n"
      "    FragColor = vec4(result, 1.0);\n"
      "}\n";

  if (!shaderProgram->addShaderFromSourceCode(QOpenGLShader::Vertex,
                                              advancedVertexShader)) {
    qDebug() << "Vertex shader compilation FAILED:" << shaderProgram->log();
    return;
  }
  if (!shaderProgram->addShaderFromSourceCode(QOpenGLShader::Fragment,
                                              advancedFragmentShader)) {
    qDebug() << "Fragment shader compilation FAILED:" << shaderProgram->log();
    return;
  }
  if (!shaderProgram->link()) {
    qDebug() << "Shader program linking FAILED:" << shaderProgram->log();
    return;
  }

  qDebug() << "Shaders compiled and linked successfully";
}

void GLWidget::setupBuffers() {
  qDebug() << "Setting up buffers...";

  if (vao.create()) {
    vao.bind();
    qDebug() << "VAO created successfully";
  }

  vbo = QOpenGLBuffer(QOpenGLBuffer::VertexBuffer);
  if (vbo.create()) {
    qDebug() << "VBO created successfully";
  }

  ibo = QOpenGLBuffer(QOpenGLBuffer::IndexBuffer);
  if (ibo.create()) {
    qDebug() << "IBO created successfully";
  }

  if (modelLoaded_) {
    updateBuffers();
  }

  vao.release();
}

void GLWidget::setupNormalShader() {
  qDebug() << "Setting up normal visualization shader...";

  normalShaderProgram = new QOpenGLShaderProgram(this);

  constexpr const char* normalVertexShader =
      "#version 330 core\n"
      "layout(location = 0) in vec3 position;\n"
      "layout(location = 2) in vec3 normal;\n"
      "\n"
      "uniform mat4 modelMatrix;\n"
      "uniform mat4 viewMatrix;\n"
      "uniform mat4 projectionMatrix;\n"
      "uniform mat3 normalMatrix;\n"
      "\n"
      "out vec3 worldPos;\n"
      "out vec3 worldNormal;\n"
      "\n"
      "void main() {\n"
      "    worldPos = vec3(modelMatrix * vec4(position, 1.0));\n"
      "    worldNormal = normalize(normalMatrix * normal);\n"
      "    gl_Position = projectionMatrix * viewMatrix * vec4(worldPos, 1.0);\n"
      "}\n";

  constexpr const char* normalGeometryShader =
      "#version 330 core\n"
      "layout(triangles) in;\n"
      "layout(line_strip, max_vertices = 6) out;\n"
      "\n"
      "in vec3 worldPos[];\n"
      "in vec3 worldNormal[];\n"
      "\n"
      "uniform float normalLength;\n"
      "uniform mat4 viewMatrix;\n"
      "uniform mat4 projectionMatrix;\n"
      "\n"
      "void GenerateLine(int index) {\n"
      "    vec3 startPos = worldPos[index];\n"
      "    vec3 endPos = startPos + worldNormal[index] * normalLength;\n"
      "    \n"
      "    gl_Position = projectionMatrix * viewMatrix * vec4(startPos, 1.0);\n"
      "    EmitVertex();\n"
      "    \n"
      "    gl_Position = projectionMatrix * viewMatrix * vec4(endPos, 1.0);\n"
      "    EmitVertex();\n"
      "    \n"
      "    EndPrimitive();\n"
      "}\n"
      "\n"
      "void main() {\n"
      "    GenerateLine(0);\n"
      "    GenerateLine(1);\n"
      "    GenerateLine(2);\n"
      "}\n";

  constexpr const char* normalFragmentShader =
      "#version 330 core\n"
      "out vec4 FragColor;\n"
      "\n"
      "uniform vec3 normalColor;\n"
      "\n"
      "void main() {\n"
      "    FragColor = vec4(normalColor, 1.0);\n"
      "}\n";

  if (!normalShaderProgram->addShaderFromSourceCode(QOpenGLShader::Vertex,
                                                    normalVertexShader)) {
    qDebug() << "Normal vertex shader compilation FAILED:"
             << normalShaderProgram->log();
    return;
  }

  if (!normalShaderProgram->addShaderFromSourceCode(QOpenGLShader::Geometry,
                                                    normalGeometryShader)) {
    qDebug() << "Normal geometry shader compilation FAILED:"
             << normalShaderProgram->log();
    return;
  }

  if (!normalShaderProgram->addShaderFromSourceCode(QOpenGLShader::Fragment,
                                                    normalFragmentShader)) {
    qDebug() << "Normal fragment shader compilation FAILED:"
             << normalShaderProgram->log();
    return;
  }

  if (!normalShaderProgram->link()) {
    qDebug() << "Normal shader program linking FAILED:"
             << normalShaderProgram->log();
    return;
  }

  qDebug() << "Normal visualization shader compiled successfully";
}

void GLWidget::setupOrigin() {
  qDebug() << "Setting up coordinate origin...";

  originShaderProgram = new QOpenGLShaderProgram(this);

  constexpr const char* originVertexShader =
      "#version 330 core\n"
      "layout(location = 0) in vec3 position;\n"
      "uniform mat4 modelViewProjection;\n"
      "uniform vec3 originColor;\n"
      "out vec3 vertexColor;\n"
      "void main() {\n"
      "    gl_Position = modelViewProjection * vec4(position, 1.0);\n"
      "    vertexColor = originColor;\n"
      "}\n";

  constexpr const char* originFragmentShader =
      "#version 330 core\n"
      "in vec3 vertexColor;\n"
      "out vec4 fragColor;\n"
      "void main() {\n"
      "    fragColor = vec4(vertexColor, 1.0);\n"
      "}\n";

  originShaderProgram->addShaderFromSourceCode(QOpenGLShader::Vertex,
                                               originVertexShader);
  originShaderProgram->addShaderFromSourceCode(QOpenGLShader::Fragment,
                                               originFragmentShader);
  originShaderProgram->link();

  QVector<float> originVertices;
  QVector<unsigned int> originIndices;

  // Простая сфера из треугольников (икосаэдр)
  constexpr const float radius = 0.03f;
  constexpr const float phi = 1.6180339887f;  // Золотое сечение

  float vertices[12][3] = {{-1, phi, 0},  {1, phi, 0},   {-1, -phi, 0},
                           {1, -phi, 0},  {0, -1, phi},  {0, 1, phi},
                           {0, -1, -phi}, {0, 1, -phi},  {phi, 0, -1},
                           {phi, 0, 1},   {-phi, 0, -1}, {-phi, 0, 1}};
  // Нормализуем и масштабируем вершины
  for (int i = 0; i < 12; ++i) {
    float len = std::sqrt(vertices[i][0] * vertices[i][0] +
                          vertices[i][1] * vertices[i][1] +
                          vertices[i][2] * vertices[i][2]);
    originVertices.append(vertices[i][0] / len * radius);
    originVertices.append(vertices[i][1] / len * radius);
    originVertices.append(vertices[i][2] / len * radius);
  }

  unsigned int faces[20][3] = {{0, 11, 5},  {0, 5, 1},  {0, 1, 7},  {0, 7, 10},
                               {0, 10, 11}, {1, 5, 9},  {5, 11, 4}, {11, 10, 2},
                               {10, 7, 6},  {7, 1, 8},  {3, 9, 4},  {3, 4, 2},
                               {3, 2, 6},   {3, 6, 8},  {3, 8, 9},  {4, 9, 5},
                               {2, 4, 11},  {6, 2, 10}, {8, 6, 7},  {9, 8, 1}};
  for (int i = 0; i < 20; ++i) {
    originIndices.append(faces[i][0]);
    originIndices.append(faces[i][1]);
    originIndices.append(faces[i][2]);
  }
  if (!originVAO.create()) {
    qDebug() << "Failed to create originVAO";
    return;
  }
  originVAO.bind();

  originVBO = QOpenGLBuffer(QOpenGLBuffer::VertexBuffer);
  if (!originVBO.create()) {
    qDebug() << "Failed to create originVBO";
    return;
  }
  originVBO.bind();
  originVBO.allocate(originVertices.data(),
                     originVertices.size() * sizeof(float));

  originIBO = QOpenGLBuffer(QOpenGLBuffer::IndexBuffer);
  if (!originIBO.create()) {
    qDebug() << "Failed to create originIBO";
    return;
  }
  originIBO.bind();
  originIBO.allocate(originIndices.data(),
                     originIndices.size() * sizeof(unsigned int));

  originShaderProgram->bind();
  originShaderProgram->setAttributeBuffer(0, GL_FLOAT, 0, 3,
                                          3 * sizeof(float));  // position
  originShaderProgram->enableAttributeArray(0);
  originShaderProgram->release();
  originVAO.release();
  qDebug() << "Coordinate origin setup completed";
}

void GLWidget::setupAxes() {
  qDebug() << "Setting up coordinate axes...";
  axesShaderProgram = new QOpenGLShaderProgram(this);

  constexpr const char* axesVertexShader =
      "#version 330 core\n"
      "layout(location = 0) in vec3 position;\n"
      "layout(location = 1) in vec3 color;\n"
      "uniform mat4 modelViewProjection;\n"
      "out vec3 vertexColor;\n"
      "void main() {\n"
      "    gl_Position = modelViewProjection * vec4(position, 1.0);\n"
      "    vertexColor = color;\n"
      "}\n";

  constexpr const char* axesFragmentShader =
      "#version 330 core\n"
      "in vec3 vertexColor;\n"
      "out vec4 fragColor;\n"
      "void main() {\n"
      "    fragColor = vec4(vertexColor, 1.0);\n"
      "}\n";

  axesShaderProgram->addShaderFromSourceCode(QOpenGLShader::Vertex,
                                             axesVertexShader);
  axesShaderProgram->addShaderFromSourceCode(QOpenGLShader::Fragment,
                                             axesFragmentShader);
  axesShaderProgram->link();

  float axesData[] = {
      // Позиция       // Цвет
      // Ось X (красная)
      0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
      // Ось Y (зелёная)
      0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
      // Ось Z (синяя)
      0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f};

  unsigned int axesIndices[] = {0, 1, 2, 3, 4, 5};

  if (!axesVAO.create()) {
    qDebug() << "Failed to create axesVAO";
    return;
  }
  axesVAO.bind();

  axesVBO = QOpenGLBuffer(QOpenGLBuffer::VertexBuffer);
  if (!axesVBO.create()) {
    qDebug() << "Failed to create axesVBO";
    return;
  }
  axesVBO.bind();
  axesVBO.allocate(axesData, sizeof(axesData));

  axesIBO = QOpenGLBuffer(QOpenGLBuffer::IndexBuffer);
  if (!axesIBO.create()) {
    qDebug() << "Failed to create axesIBO";
    return;
  }
  axesIBO.bind();
  axesIBO.allocate(axesIndices, sizeof(axesIndices));

  axesShaderProgram->bind();
  axesShaderProgram->setAttributeBuffer(0, GL_FLOAT, 0, 3,
                                        6 * sizeof(float));  // position
  axesShaderProgram->enableAttributeArray(0);
  axesShaderProgram->setAttributeBuffer(1, GL_FLOAT, 3 * sizeof(float), 3,
                                        6 * sizeof(float));  // color
  axesShaderProgram->enableAttributeArray(1);
  axesShaderProgram->release();
  axesVAO.release();
  setupTextLabels();
  qDebug() << "Coordinate axes setup completed";
}

void GLWidget::setupTextLabels() {
  qDebug() << "Setting up text labels for axes...";
  textShaderProgram = new QOpenGLShaderProgram(this);

  constexpr const char* textVertexShader =
      "#version 330 core\n"
      "layout(location = 0) in vec3 position;\n"
      "layout(location = 1) in vec2 texCoord;\n"
      "uniform mat4 modelViewProjection;\n"
      "out vec2 TexCoord;\n"
      "void main() {\n"
      "    gl_Position = modelViewProjection * vec4(position, 1.0);\n"
      "    TexCoord = texCoord;\n"
      "}\n";

  constexpr const char* textFragmentShader =
      "#version 330 core\n"
      "in vec2 TexCoord;\n"
      "out vec4 fragColor;\n"
      "uniform sampler2D textTexture;\n"
      "void main() {\n"
      "    vec4 sampled = texture(textTexture, TexCoord);\n"
      "    fragColor = vec4(sampled.rgb, sampled.a);\n"
      "    if (fragColor.a < 0.1) discard;\n"
      "}\n";

  textShaderProgram->addShaderFromSourceCode(QOpenGLShader::Vertex,
                                             textVertexShader);
  textShaderProgram->addShaderFromSourceCode(QOpenGLShader::Fragment,
                                             textFragmentShader);
  textShaderProgram->link();

  QFont font;
  font.setPointSize(16);
  font.setBold(true);

  QImage image(64, 64, QImage::Format_RGBA8888);

  QPainter painter(&image);
  painter.setFont(font);
  painter.setRenderHint(QPainter::Antialiasing);

  QString labels[] = {"X", "Y", "Z"};

  for (int i = 0; i < 3; ++i) {
    image.fill(QColor(0, 0, 0, 200));
    painter.setPen(Qt::white);
    painter.drawText(image.rect(), Qt::AlignCenter, labels[i]);
    textTextures[i] = new QOpenGLTexture(flipVertical(image));
    textTextures[i]->setMinificationFilter(QOpenGLTexture::Linear);
    textTextures[i]->setMagnificationFilter(QOpenGLTexture::Linear);
  }

  painter.end();

  float textData[] = {
      // X
      1.1f, -0.05f, -0.05f, 0.0f, 0.0f, 1.2f, -0.05f, -0.05f, 1.0f, 0.0f, 1.2f,
      0.05f, -0.05f, 1.0f, 1.0f, 1.1f, 0.05f, -0.05f, 0.0f, 1.0f,
      // Y
      -0.05f, 1.1f, -0.05f, 0.0f, 0.0f, 0.05f, 1.1f, -0.05f, 1.0f, 0.0f, 0.05f,
      1.2f, -0.05f, 1.0f, 1.0f, -0.05f, 1.2f, -0.05f, 0.0f, 1.0f,
      // Z
      -0.05f, -0.05f, 1.1f, 0.0f, 0.0f, 0.05f, -0.05f, 1.1f, 1.0f, 0.0f, 0.05f,
      0.05f, 1.2f, 1.0f, 1.0f, -0.05f, 0.05f, 1.2f, 0.0f, 1.0f};

  unsigned int textIndices[] = {0, 1, 2, 2, 3, 0,  4,  5,  6,
                                6, 7, 4, 8, 9, 10, 10, 11, 8};

  if (!textVAO.create()) {
    qDebug() << "Failed to create textVAO";
    return;
  }
  textVAO.bind();

  textVBO = QOpenGLBuffer(QOpenGLBuffer::VertexBuffer);
  if (!textVBO.create()) {
    qDebug() << "Failed to create textVBO";
    return;
  }
  textVBO.bind();
  textVBO.allocate(textData, sizeof(textData));

  textIBO = QOpenGLBuffer(QOpenGLBuffer::IndexBuffer);
  if (!textIBO.create()) {
    qDebug() << "Failed to create textIBO";
    return;
  }
  textIBO.bind();
  textIBO.allocate(textIndices, sizeof(textIndices));

  textShaderProgram->bind();
  textShaderProgram->setAttributeBuffer(0, GL_FLOAT, 0, 3, 5 * sizeof(float));
  textShaderProgram->enableAttributeArray(0);
  textShaderProgram->setAttributeBuffer(1, GL_FLOAT, 3 * sizeof(float), 2,
                                        5 * sizeof(float));
  textShaderProgram->enableAttributeArray(1);
  textShaderProgram->release();

  textVAO.release();

  qDebug() << "Text labels setup completed";
}

void GLWidget::setupVertexShader() {
  qDebug() << "Setting up vertex point shader...";

  vertexShaderProgram = new QOpenGLShaderProgram(this);

  constexpr const char* vertexPointVertexShader =
      "#version 330 core\n"
      "layout(location = 0) in vec3 position;\n"
      "uniform mat4 modelViewProjection;\n"
      "uniform vec3 vertexColor;\n"
      "out vec3 pointColor;\n"
      "void main() {\n"
      "    gl_Position = modelViewProjection * vec4(position, 1.0);\n"
      "    pointColor = vertexColor;\n"
      "}\n";

  constexpr const char* vertexPointFragmentShader =
      "#version 330 core\n"
      "in vec3 pointColor;\n"
      "out vec4 fragColor;\n"
      "void main() {\n"
      "    fragColor = vec4(pointColor, 1.0);\n"
      "}\n";

  vertexShaderProgram->addShaderFromSourceCode(QOpenGLShader::Vertex,
                                               vertexPointVertexShader);
  vertexShaderProgram->addShaderFromSourceCode(QOpenGLShader::Fragment,
                                               vertexPointFragmentShader);

  if (!vertexShaderProgram->link()) {
    qDebug() << "Vertex point shader linking FAILED:"
             << vertexShaderProgram->log();
    return;
  }

  qDebug() << "Vertex point shader compiled successfully";
}

void GLWidget::setupVertexPointShader() {
  vertexPointShaderProgram = new QOpenGLShaderProgram(this);

  constexpr const char* vertexShaderSource =
      "#version 330 core\n"
      "layout(location = 0) in vec3 position;\n"
      "uniform mat4 modelViewProjection;\n"
      "uniform float pointSize;\n"
      "void main() {\n"
      "    gl_Position = modelViewProjection * vec4(position, 1.0);\n"
      "    gl_PointSize = pointSize;\n"
      "}\n";

  constexpr const char* fragmentShaderSource =
      "#version 330 core\n"
      "uniform vec3 vertexColor;\n"
      "uniform int displayType;\n"
      "out vec4 fragColor;\n"
      "void main() {\n"
      "    if (displayType == 0) discard;\n"
      "    vec2 coord = gl_PointCoord - vec2(0.5, 0.5);\n"
      "    if (displayType == 1) {\n"
      "        float dist = length(coord);\n"
      "        if (dist > 0.5) discard;\n"
      "        float alpha = 1.0 - smoothstep(0.4, 0.5, dist);\n"
      "        fragColor = vec4(vertexColor, alpha);\n"
      "    } else if (displayType == 2) {\n"
      "        fragColor = vec4(vertexColor, 1.0);\n"
      "    } else {\n"
      "        discard;\n"
      "    }\n"
      "}\n";

  vertexPointShaderProgram->addShaderFromSourceCode(QOpenGLShader::Vertex,
                                                    vertexShaderSource);
  vertexPointShaderProgram->addShaderFromSourceCode(QOpenGLShader::Fragment,
                                                    fragmentShaderSource);

  if (!vertexPointShaderProgram->link()) {
    qDebug() << "Vertex point shader linking failed:"
             << vertexPointShaderProgram->log();
  }
}

/// == Update методы ==

void GLWidget::updateModel() {
  if (!facade_) {
    qDebug() << "Facade not set!";
    return;
  }
  rotationTime_ = 0;

  const ObjModel& newModel = facade_->getObjModel();
  qDebug() << "=== MODEL UPDATE DIAGNOSTICS ===";
  qDebug() << "newModel.edges.size():" << newModel.edges.size();
  qDebug() << "newModel.vertices.size():" << newModel.vertices.size();
  qDebug() << "current model_.edges.size():" << model_.edges.size();
  qDebug() << "================================";
  if (!newModel.renderVertices.isEmpty() && !newModel.renderIndices.isEmpty()) {
    model_ = newModel;
    qDebug() << "After copy - model_.edges.size():" << model_.edges.size();
    modelLoaded_ = true;
    hasMaterials_ = !model_.materials.isEmpty();
    if (!model_.filePath.isEmpty()) currentModelPath_ = model_.filePath;

    qDebug() << "Model updated successfully:";
    qDebug() << "  Vertices:" << model_.vertices.size();
    qDebug() << "  Faces:" << model_.faces.size();
    qDebug() << "  Render vertices:" << model_.renderVertices.size();
    qDebug() << "  Render indices:" << model_.renderIndices.size();
    qDebug() << "  Has materials:" << hasMaterials_;

    QString texturePath = "";
    for (const auto& mat : model_.materials) {
      if (!mat.textureMap.isEmpty()) {
        texturePath = mat.textureMap;
        if (!QFileInfo(texturePath).isAbsolute() &&
            !currentModelPath_.isEmpty()) {
          QFileInfo objFileInfo(currentModelPath_);
          texturePath = objFileInfo.absolutePath() + "/" + texturePath;
        }
        break;
      }
    }
    if (!texturePath.isEmpty() && texturePath_ != texturePath) {
      clearTexture();
      loadTexture(texturePath);
      texturePath_ = texturePath;
    } else if (texturePath.isEmpty() && texture) {
      clearTexture();
    }

    if (context()) {
      makeCurrent();
      if (vao.isCreated()) vao.destroy();
      if (vbo.isCreated()) vbo.destroy();
      if (ibo.isCreated()) ibo.destroy();
      validEdgeCount_ = 0;
      updateBuffers();
      doneCurrent();
    }
    recalcAllModelMetrics();
    update();
  } else {
    qDebug() << "Model has no render data";
    modelLoaded_ = false;
    hasMaterials_ = false;
    clearTexture();
    if (context()) {
      makeCurrent();
      if (vao.isCreated()) vao.destroy();
      if (vbo.isCreated()) vbo.destroy();
      if (ibo.isCreated()) ibo.destroy();
      validEdgeCount_ = 0;
      doneCurrent();
    }
  }
}

void GLWidget::updateBuffers() {
  SCOPE_TIMER_WARN("GLWidget::updateBuffers", 100.0);
  if (!modelLoaded_ || model_.renderVertices.isEmpty() ||
      model_.renderIndices.isEmpty()) {
    qDebug() << "Can't update buffers: model not loaded or empty";
    return;
  }

  qDebug() << "Updating buffers with model data...";
  qDebug() << "Vertices size:" << model_.renderVertices.size()
           << "Indices size:" << model_.renderIndices.size();
  qDebug() << "Has materials:" << hasMaterials_;

  if (vao.isCreated()) vao.destroy();
  if (vbo.isCreated()) vbo.destroy();
  if (ibo.isCreated()) ibo.destroy();
  if (!vao.create()) {
    qDebug() << "Failed to create VAO";
    return;
  }
  vao.bind();

  if (!vbo.create()) {
    qDebug() << "Failed to create VBO";
    return;
  }
  vbo.bind();
  vbo.allocate(model_.renderVertices.data(),
               model_.renderVertices.size() * sizeof(float));

  if (!ibo.create()) {
    qDebug() << "Failed to create VBO";
    return;
  }
  ibo.bind();
  qDebug() << "Allocating IBO with size:"
           << model_.renderIndices.size() * sizeof(unsigned int);
  ibo.allocate(model_.renderIndices.data(),
               model_.renderIndices.size() * sizeof(unsigned int));

  int stride = 14 * sizeof(float);
  shaderProgram->bind();
  shaderProgram->setAttributeBuffer(0, GL_FLOAT, 0, 3, stride);  // position
  shaderProgram->enableAttributeArray(0);
  if (!model_.texCoords.isEmpty()) {
    shaderProgram->setAttributeBuffer(1, GL_FLOAT, 3 * sizeof(float), 2,
                                      stride);  // texCoord
    shaderProgram->enableAttributeArray(1);
  } else {
    shaderProgram->disableAttributeArray(1);  // Disable if no texture coords
  }
  shaderProgram->setAttributeBuffer(2, GL_FLOAT, 5 * sizeof(float), 3,
                                    stride);  // normal
  shaderProgram->enableAttributeArray(2);
  shaderProgram->setAttributeBuffer(3, GL_FLOAT, 8 * sizeof(float), 3,
                                    stride);  // materialColor
  shaderProgram->enableAttributeArray(3);
  shaderProgram->setAttributeBuffer(4, GL_FLOAT, 11 * sizeof(float), 3,
                                    stride);  // bary
  shaderProgram->enableAttributeArray(4);
  shaderProgram->release();
  vao.release();

  GLint location;
  location = shaderProgram->attributeLocation("position");
  if (location == -1) qDebug() << "Attribute 'position' not found";
  location = shaderProgram->attributeLocation("texCoord");
  if (location == -1) qDebug() << "Attribute 'texCoord' not found";
  location = shaderProgram->attributeLocation("normal");
  if (location == -1) qDebug() << "Attribute 'normal' not found";
  location = shaderProgram->attributeLocation("materialColor");
  if (location == -1) qDebug() << "Attribute 'materialColor' not found";

  qDebug() << "Buffers updated successfully with material colors";
}

void GLWidget::updateLightingUniforms() {
  if (!shaderProgram) return;
  const Light& light = lightingSystem_.getMainLight();
  const Material& material = lightingSystem_.getMaterial();

  shaderProgram->setUniformValue("light.type", static_cast<int>(light.type));
  shaderProgram->setUniformValue("light.position", light.position);
  shaderProgram->setUniformValue("light.direction", light.direction);
  shaderProgram->setUniformValue(
      "light.ambient",
      QVector3D(light.ambient.x(), light.ambient.y(), light.ambient.z()));
  shaderProgram->setUniformValue(
      "light.diffuse",
      QVector3D(light.diffuse.x(), light.diffuse.y(), light.diffuse.z()));
  shaderProgram->setUniformValue(
      "light.specular",
      QVector3D(light.specular.x(), light.specular.y(), light.specular.z()));

  shaderProgram->setUniformValue("light.constant", light.constant);
  shaderProgram->setUniformValue("light.linear", light.linear);
  shaderProgram->setUniformValue("light.quadratic", light.quadratic);
  shaderProgram->setUniformValue("light.cutOff",
                                 qCos(qDegreesToRadians(light.cutOff)));
  shaderProgram->setUniformValue("light.outerCutOff",
                                 qCos(qDegreesToRadians(light.outerCutOff)));

  // Настройки материала
  shaderProgram->setUniformValue(
      "material.ambient", QVector3D(material.ambient.x(), material.ambient.y(),
                                    material.ambient.z()));
  shaderProgram->setUniformValue(
      "material.diffuse", QVector3D(material.diffuse.x(), material.diffuse.y(),
                                    material.diffuse.z()));
  shaderProgram->setUniformValue(
      "material.specular",
      QVector3D(material.specular.x(), material.specular.y(),
                material.specular.z()));
  shaderProgram->setUniformValue(
      "material.emission",
      QVector3D(material.emission.x(), material.emission.y(),
                material.emission.z()));
  shaderProgram->setUniformValue("material.shininess", material.shininess);

  // Общие настройки
  shaderProgram->setUniformValue("lightingEnabled",
                                 lightingSystem_.isLightingEnabled());

  // Позиция камеры для вычисления бликов
  QVector3D cameraPos = QVector3D(0, 0, cameraDistance_);
  QMatrix4x4 cameraTransform;
  cameraTransform.rotate(cameraRotation_.x(), 1.0f, 0.0f, 0.0f);
  cameraTransform.rotate(cameraRotation_.y(), 0.0f, 1.0f, 0.0f);
  QVector3D worldCameraPos = cameraTransform.map(cameraPos);
  shaderProgram->setUniformValue("viewPos", worldCameraPos);
}

/// == Render методы ==

void GLWidget::renderOrigin(const QMatrix4x4& mvp) {
  if (!originShaderProgram) return;
  glDisable(GL_DEPTH_TEST);

  originShaderProgram->bind();
  originShaderProgram->setUniformValue("modelViewProjection", mvp);
  originShaderProgram->setUniformValue("originColor",
                                       QVector3D(0.0f, 0.0f, 0.0f));

  originVAO.bind();
  originIBO.bind();
  glDrawElements(GL_TRIANGLES, 60, GL_UNSIGNED_INT, nullptr);
  originIBO.release();
  originVAO.release();

  originShaderProgram->release();
  glEnable(GL_DEPTH_TEST);
}

void GLWidget::renderAxes(const QMatrix4x4& mvp) {
  if (!axesShaderProgram) return;

  glDisable(GL_DEPTH_TEST);
  glLineWidth(3.0f);

  axesShaderProgram->bind();
  axesShaderProgram->setUniformValue("modelViewProjection", mvp);

  axesVAO.bind();
  axesIBO.bind();
  glDrawElements(GL_LINES, 6, GL_UNSIGNED_INT, nullptr);
  axesIBO.release();
  axesVAO.release();

  axesShaderProgram->release();

  if (textShaderProgram) {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    textShaderProgram->bind();
    textShaderProgram->setUniformValue("modelViewProjection", mvp);

    textVAO.bind();
    textIBO.bind();

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    for (int i = 0; i < 3; ++i) {
      textTextures[i]->bind(0);
      textShaderProgram->setUniformValue("textTexture", 0);
      glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT,
                     (void*)(i * 6 * sizeof(unsigned int)));
      textTextures[i]->release();
    }

    textIBO.release();
    textVAO.release();

    textShaderProgram->release();
    glDisable(GL_BLEND);
  }
  glEnable(GL_DEPTH_TEST);
}

void GLWidget::renderVertexPoints(const QMatrix4x4& mvp) {
  if (vertexDisplayType_ == VertexDisplayType::NONE ||
      !vertexPointShaderProgram) {
    return;
  }
  glEnable(GL_PROGRAM_POINT_SIZE);
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  vertexPointShaderProgram->bind();
  vertexPointShaderProgram->setUniformValue("modelViewProjection", mvp);
  vertexPointShaderProgram->setUniformValue("vertexColor", vertexColor_);
  vertexPointShaderProgram->setUniformValue("pointSize", vertexSize_);
  vertexPointShaderProgram->setUniformValue(
      "displayType", static_cast<int>(vertexDisplayType_));

  vao.bind();
  glDrawArrays(GL_POINTS, 0, model_.renderVertices.size() / 14);
  vao.release();

  vertexPointShaderProgram->release();
  glDisable(GL_BLEND);
  glDisable(GL_PROGRAM_POINT_SIZE);
}

void GLWidget::renderNormals(const QMatrix4x4& modelMatrix,
                             const QMatrix4x4& viewMatrix,
                             const QMatrix4x4& projectionMatrix) {
  if (!lightingSystem_.isShowNormals() || !normalShaderProgram ||
      !modelLoaded_) {
    return;
  }

  QMatrix3x3 normalMatrix = modelMatrix.normalMatrix();

  normalShaderProgram->bind();
  normalShaderProgram->setUniformValue("modelMatrix", modelMatrix);
  normalShaderProgram->setUniformValue("viewMatrix", viewMatrix);
  normalShaderProgram->setUniformValue("projectionMatrix", projectionMatrix);
  normalShaderProgram->setUniformValue("normalMatrix", normalMatrix);
  normalShaderProgram->setUniformValue("normalLength",
                                       lightingSystem_.getNormalLength());
  normalShaderProgram->setUniformValue("normalColor",
                                       QVector3D(1.0f, 1.0f, 0.0f));

  vao.bind();
  glDrawElements(GL_TRIANGLES, model_.renderIndices.size(), GL_UNSIGNED_INT,
                 nullptr);
  vao.release();

  normalShaderProgram->release();
}

/// == Основные GL методы (Инициализация, Resize и Paint)

void GLWidget::initializeGL() {
  qDebug() << "=== initializeGL() started ===";

  initializeOpenGLFunctions();

  qDebug() << "OpenGL Version:" << (const char*)glGetString(GL_VERSION);
  qDebug() << "OpenGL Vendor:" << (const char*)glGetString(GL_VENDOR);
  qDebug() << "OpenGL Renderer:" << (const char*)glGetString(GL_RENDERER);
  qDebug() << "GLSL Version:"
           << (const char*)glGetString(GL_SHADING_LANGUAGE_VERSION);

  // Базовые настройки OpenGL
  glEnable(GL_DEPTH_TEST);
  glEnable(GL_CULL_FACE);
  glCullFace(GL_BACK);
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  // Очистка буфера
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  // Настройка шейдеров, буферов и вспомогательных объектов
  setupShaders();
  setupNormalShader();
  setupBuffers();
  setupAxes();
  setupVertexShader();
  setupVertexPointShader();
  setupOrigin();

  // Загрузка сохранённых настроек
  const UiSettings u = s21::SettingsStore::load();
  applySettings(u);

  update();
  qDebug() << "=== initializeGL() completed ===";
}

void GLWidget::resizeGL(int w, int h) {
  qDebug() << "resizeGL called with dimensions:" << w << "x" << h;
  glViewport(0, 0, w, h);
  GLint viewport[4];
  glGetIntegerv(GL_VIEWPORT, viewport);
  qDebug() << "Viewport set to:" << viewport[0] << viewport[1] << viewport[2]
           << viewport[3];
}

void GLWidget::paintGL() {
  static int frameCount = 0;
  frameCount++;
  glClearColor(backgroundColor_.redF(), backgroundColor_.greenF(),
               backgroundColor_.blueF(), backgroundColor_.alphaF());
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  if (!shaderProgram) {
    return;
  }

  rotationAngle_ += rotationSpeed_;
  if (rotationAngle_ > 360.0f) rotationAngle_ -= 360.0f;

  QMatrix4x4 modelMatrix;
  modelMatrix.rotate(rotationAngle_, 0.0f, 1.0f, 0.0f);
  modelMatrix.rotate(cameraRotation_.x(), 1.0f, 0.0f, 0.0f);
  modelMatrix.rotate(cameraRotation_.y(), 0.0f, 1.0f, 0.0f);

  QMatrix4x4 viewMatrix;
  viewMatrix.translate(0.0f, 0.0f, -cameraDistance_);

  QMatrix4x4 projectionMatrix = getProjectionMatrix();

  QMatrix4x4 mvp = projectionMatrix * viewMatrix * modelMatrix;

  GLint viewport[4];
  glGetIntegerv(GL_VIEWPORT, viewport);
  QVector2D viewportSize(viewport[2], viewport[3]);

  if (axesVisible_) {
    renderAxes(mvp);
    renderOrigin(mvp);
  }

  if (!modelLoaded_ || model_.renderIndices.isEmpty() || !vao.isCreated()) {
    if (frameCount <= 3) {
      qDebug() << "Frame" << frameCount
               << "- no model to render or VAO not ready";
      qDebug() << "  Model loaded:" << modelLoaded_;
      qDebug() << "  Render indices size:" << model_.renderIndices.size();
      qDebug() << "  VAO created:" << vao.isCreated();
    }
    return;
  }
  const size_t vertexCount = static_cast<size_t>(model_.vertices.size());
  validEdgeCount_ = 0;
  if (model_.edges.isEmpty() || model_.vertices.isEmpty()) {
    qDebug() << "No edges or vertices - wireframe buffer cleared";
    return;
  }

  qDebug() << "Updating wireframe buffer...";
  qDebug() << "Total edges in model:" << model_.edges.size();
  qDebug() << "Total vertices in model:" << model_.vertices.size();

  for (const Edge& edge : model_.edges) {
    if (edge.p1_index < vertexCount && edge.p2_index < vertexCount) {
      validEdgeCount_++;
    }
  }

  qDebug() << "Valid edges found:" << validEdgeCount_ << "out of"
           << model_.edges.size();

  if (validEdgeCount_ == 0) {
    qDebug() << "No valid edges found!";
    return;
  }

  qDebug() << "Rendering wireframe edges - count:" << validEdgeCount_;

  if (model_.renderVertices.size() < 14 ||
      (model_.renderVertices.size() % 14) != 0) {
    qDebug() << "Invalid render vertices data - size:"
             << model_.renderVertices.size();
    return;
  }

  QMatrix3x3 normalMatrix = modelMatrix.normalMatrix();
  vao.bind();
  shaderProgram->bind();

  shaderProgram->setUniformValue("modelMatrix", modelMatrix);
  shaderProgram->setUniformValue("viewMatrix", viewMatrix);
  shaderProgram->setUniformValue("projectionMatrix", projectionMatrix);
  shaderProgram->setUniformValue("normalMatrix", normalMatrix);
  shaderProgram->setUniformValue("viewportSize", viewportSize);

  updateLightingUniforms();

  if (wireframeMode_) {
    shaderProgram->setUniformValue("wireframeMode", true);
    shaderProgram->setUniformValue("edgeColor", edgeColor_);
    shaderProgram->setUniformValue("vertexColor", vertexColor_);
    shaderProgram->setUniformValue("useTexture", false);
    shaderProgram->setUniformValue("lineType", static_cast<int>(lineType_));

    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    glEnable(GL_DEPTH_TEST);

    if (lineType_ == LineType::SOLID) {
      // Двухпроходный рендеринг для режима "сплошные линии"

      if (twoSidedRendering_) {
        // Проход 1: Рисуем все линии как видимые (передние и задние грани)
        // glDisable(GL_CULL_FACE);
        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK);
        shaderProgram->setUniformValue("isHiddenLine", false);
        glDepthFunc(GL_LEQUAL);
        glDrawElements(GL_TRIANGLES, model_.renderIndices.size(),
                       GL_UNSIGNED_INT, nullptr);

        // Проход 2: Рисуем скрытые линии пунктиром
        // Включаем culling только для задних граней, чтобы определить скрытые
        // линии
        glCullFace(GL_FRONT);  // Рендерим только задние грани
        shaderProgram->setUniformValue("isHiddenLine", true);
        glDepthFunc(GL_GREATER);
        glDrawElements(GL_TRIANGLES, model_.renderIndices.size(),
                       GL_UNSIGNED_INT, nullptr);

        // Возвращаем настройки
        if (twoSidedRendering_) {
          glDisable(GL_CULL_FACE);
        } else {
          glEnable(GL_CULL_FACE);
          glCullFace(GL_BACK);
        }
      } else {
        // Стандартная логика для односторонних моделей
        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK);

        // Проход 1: Рисуем видимые рёбра сплошными линиями
        shaderProgram->setUniformValue("isHiddenLine", false);
        glDepthFunc(GL_LEQUAL);
        glDrawElements(GL_TRIANGLES, model_.renderIndices.size(),
                       GL_UNSIGNED_INT, nullptr);

        // Проход 2: Рисуем скрытые рёбра пунктиром
        shaderProgram->setUniformValue("isHiddenLine", true);
        glDepthFunc(GL_GREATER);
        glDrawElements(GL_TRIANGLES, model_.renderIndices.size(),
                       GL_UNSIGNED_INT, nullptr);
      }

      // Возвращаем нормальную функцию глубины
      glDepthFunc(GL_LESS);
    } else {
      // Однопроходный рендеринг для пунктирных и штрихпунктирных линий
      shaderProgram->setUniformValue("isHiddenLine", false);
      glDepthFunc(GL_LESS);
      glDrawElements(GL_TRIANGLES, model_.renderIndices.size(), GL_UNSIGNED_INT,
                     nullptr);
    }

    glLineWidth(edgeThickness_);
    if (!model_.vertices.isEmpty() && !model_.edges.isEmpty()) {
      const size_t vertexCount = static_cast<size_t>(model_.vertices.size());
      for (const Edge& edge : model_.edges) {
        if (edge.p1_index != static_cast<size_t>(-1) &&
            edge.p2_index != static_cast<size_t>(-1) &&
            edge.p1_index < vertexCount && edge.p2_index < vertexCount) {
          const QVector3D& v1 = model_.vertices[edge.p1_index];
          const QVector3D& v2 = model_.vertices[edge.p2_index];

          glBegin(GL_LINES);
          glVertex3f(v1.x(), v1.y(), v1.z());
          glVertex3f(v2.x(), v2.y(), v2.z());
          glEnd();
        }
      }
    }
    shaderProgram->release();
    renderVertexPoints(mvp);
  } else {
    shaderProgram->setUniformValue("wireframeMode", false);
    shaderProgram->setUniformValue("useTexture", texture != nullptr);
    shaderProgram->setUniformValue("isHiddenLine", false);

    if (texture) {
      texture->bind(0);
      shaderProgram->setUniformValue("textureSampler", 0);
    }

    if (twoSidedRendering_) {
      glDisable(GL_CULL_FACE);
    } else {
      glEnable(GL_CULL_FACE);
    }
    glCullFace(GL_BACK);

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glDrawElements(GL_TRIANGLES, model_.renderIndices.size(), GL_UNSIGNED_INT,
                   nullptr);

    if (texture) texture->release();
    shaderProgram->release();
    renderVertexPoints(mvp);
    renderNormals(modelMatrix, viewMatrix, projectionMatrix);
  }

  vao.release();
  glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

  if (frameCount <= 3) {
    qDebug() << "Frame" << frameCount << "rendered successfully";
    qDebug() << "Wireframe mode:" << wireframeMode_
             << "Line type:" << static_cast<int>(lineType_);
  }
}