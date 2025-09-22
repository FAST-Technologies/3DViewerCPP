#ifndef CPP4_3DVIEWER_V2_0_OBJLOADER_OBJLOADER_H_
#define CPP4_3DVIEWER_V2_0_OBJLOADER_OBJLOADER_H_

/// \file
/// \brief Модель данных OBJ/MTL, загрузчик и утилиты геометрического анализа.
/// \details
///  - ObjModel хранит сырые данные (вершины, нормали, UV, грани, материалы) и
///  производные буферы для рендера.
///  - ObjLoader загружает OBJ/MTL из файла или строки, логирует MTL-парсинг.
///  - GeometryAnalyzer выполняет простые операции анализа (копланарность,
///  объединение по материалам, подсчёт рёбер).

#include <QColor>
#include <QMap>
#include <QPair>
#include <QSet>
#include <QString>
#include <QVector2D>
#include <QVector3D>
#include <QVector>
#include <string>

#include "../constant_types.h"
#include "../scope_timer/scope_timer.h"
#include "../settings_store/settings_store.h"

namespace s21 {

/// \brief Вершина с позициями/UV/нормалью. Значения по умолчанию: tex=(0,0),
/// n=(0,0,1).
struct Vertex {
  QVector3D position;  ///< Позиция вершины.
  QVector2D texCoord;  ///< Координаты вершины.
  QVector3D normal;    ///< Нормаль вершины.

  /// \brief Конструктор структуры вершины
  Vertex() : position(0, 0, 0), texCoord(0, 0), normal(0, 0, 1) {}
  explicit Vertex(const QVector3D& pos)
      : position(pos), texCoord(0, 0), normal(0, 0, 1) {}

  /// \brief Метод по получению позиции вершины
  const QVector3D& getVertexPosition() const { return position; }

  /// \brief Метод по получению текстурных координат вершины
  const QVector2D& getVertexTexture() const { return texCoord; }

  /// \brief Метод по получению нормали вершины
  const QVector3D& getVertexNormal() const { return normal; }
};

/// \brief Треугольная грань с индексами V/VT/VN и именем материала.
struct Face {
  int vertexIndex[3];  ///< Целочисленный массив вершин.
  int texCoordIndex[3];  ///< Целочисленный массив координат.
  int normalIndex[3];  ///< Целочисленный массив нормалей.
  QString material;  ///< Строка значений-материалов.

  /// \brief Конструктор структуры грани
  Face() {
    for (int i = 0; i < 3; ++i) {
      vertexIndex[i] = -1;
      texCoordIndex[i] = -1;
      normalIndex[i] = -1;
    }
    material = "";
  }

  /// \brief Метод по получению материала грани
  const QString& getFaceMaterial() const { return material; }
};

/// \brief Ненаправленное ребро (индексы вершин).
struct Edge {
  size_t p1_index;
  size_t p2_index;

  /// \brief Конструктор структуры ребра
  Edge()
      : p1_index(static_cast<size_t>(-1)), p2_index(static_cast<size_t>(-1)) {}
  Edge(size_t p1, size_t p2) : p1_index(p1), p2_index(p2) {}
};

/// \brief Тип освещения, используемый в проекте.
struct Light {
  QVector3D position;   ///< Позиция источника света.
  QVector3D direction;  ///< Вектор направления распространения света.
  QVector4D ambient;  ///< Характеристика типа света: ambient.
  QVector4D diffuse;  ///< Характеристика типа света: diffuse.
  QVector4D specular;  ///< Характеристика типа света: specular.
  QVector4D emission;  ///< Характеристика типа света: emission.

  // Параметры затухания
  float constant;   ///< Постоянный.
  float linear;     ///< Линейный.
  float quadratic;  ///< Квадратичный.

  // Настройки для прожектора
  float cutOff;
  float outerCutOff;

  // Настройки типа освещения
  LightType type;  ///< Тип освещения.
  bool enabled;    ///< Флаг-статус о включении света.

  /// \brief Конструктор структуры света
  Light()
      : position({0.0f, 2.0f, 2.0f}),
        direction({0.0f, -1.0f, -1.0f}),
        ambient({0.3f, 0.3f, 0.3f, 1.0f}),
        diffuse({0.8f, 0.8f, 0.8f, 1.0f}),
        specular({1.0f, 1.0f, 1.0f, 1.0f}),
        emission({0.0f, 0.0f, 0.0f, 1.0f}),
        constant(1.0f),
        linear(0.07f),
        quadratic(0.017f),
        cutOff(12.5f),
        outerCutOff(17.5f),
        type(s21::LightType::DIRECTIONAL),
        enabled(true) {}

  /// \brief Метод по установки света вида ambient.
  void setAmbientColor(const QColor& color) {
    ambient =
        QVector4D(color.redF(), color.greenF(), color.blueF(), color.alphaF());
  }

  /// \brief Метод по установки света вида diffuse.
  void setDiffuseColor(const QColor& color) {
    diffuse =
        QVector4D(color.redF(), color.greenF(), color.blueF(), color.alphaF());
  }

  /// \brief Метод по установки света вида specular.
  void setSpecularColor(const QColor& color) {
    specular =
        QVector4D(color.redF(), color.greenF(), color.blueF(), color.alphaF());
  }

  /// \brief Метод по установки света вида emission.
  void setEmissionColor(const QColor& color) {
    emission =
        QVector4D(color.redF(), color.greenF(), color.blueF(), color.alphaF());
  }

  /// \brief Метод по получению цвета света вида ambient через пространственные
  /// координаты.
  QColor getAmbientQColor() const {
    return QColor::fromRgbF(ambient.x(), ambient.y(), ambient.z(), ambient.w());
  }

  /// \brief Метод по получению цвета света вида diffuse через пространственные
  /// координаты.
  QColor getDiffuseQColor() const {
    return QColor::fromRgbF(diffuse.x(), diffuse.y(), diffuse.z(), diffuse.w());
  }

  /// \brief Метод по получению цвета света вида specular через пространственные
  /// координаты.
  QColor getSpecularQColor() const {
    return QColor::fromRgbF(specular.x(), specular.y(), specular.z(),
                            specular.w());
  }

  /// \brief Метод по получению цвета света вида emission через пространственные
  /// координаты.
  QColor getEmissionQColor() const {
    return QColor::fromRgbF(emission.x(), emission.y(), emission.z(),
                            emission.w());
  }
};

/// \brief Материал из MTL (диффузный/окружающий/зеркальный/эмиссионный цвет,
/// карта и пр.).
struct Material {
  // QColor diffuse;
  QVector4D ambient;  ///< Характеристика типа света для материала: ambient.
  QVector4D diffuse;  ///< Характеристика типа света для материала: diffuse.
  QVector4D specular;  ///< Характеристика типа света для материала: specular.
  QVector4D emission;  ///< Характеристика типа света для материала: emission.
  float shininess;     ///< Величина блеска.
  float dissolve;  ///< Величина коэффициента расстворения.
  int illuminationModel;  ///< Модель освещения материала.
  QString textureMap;  ///< Строка пути для текстуры материала.

  /// \brief Конструктор структуры материала.
  Material()
      :  // diffuse(Qt::white), - возможна инициализация через QColor
        ambient(0.2f, 0.2f, 0.2f, 1.0f),
        diffuse(0.8f, 0.8f, 0.8f, 1.0f),
        specular(0.5f, 0.5f, 0.5f, 1.0f),
        emission(0.0f, 0.0f, 0.0f, 1.0f),
        shininess(32.0f),
        dissolve(1.0f),
        illuminationModel(2),
        textureMap("") {}

  /// \brief Метод по получению вида цвета типа diffuse.
  const QVector4D& getDiffuse() const { return diffuse; }

  /// \brief Метод по получению вида цвета типа ambient.
  const QVector4D& getAmbient() const { return ambient; }

  /// \brief Метод по получению вида цвета типа specular.
  const QVector4D& getSpecular() const { return specular; }

  /// \brief Метод по получению вида цвета типа emission.
  const QVector4D& getEmission() const { return emission; }

  /// \brief Метод по получению величины блеска.
  const float& getShininess() const { return shininess; }

  /// \brief Метод по получению величины коэффициента растворения.
  const float& getDissolve() const { return dissolve; }

  /// \brief Метод по получению значения вида модели освешения материала.
  const int& getIlluminationModel() const { return illuminationModel; }

  /// \brief Метод установки величины блеска.
  void setShininess(float value) { shininess = value; }

  /// \brief Метод по получению текстуры материала.
  const QString& getTextureMap() const { return textureMap; }

  /// \brief Метод по установки света вида ambient.
  void setAmbientColor(const QColor& color) {
    ambient =
        QVector4D(color.redF(), color.greenF(), color.blueF(), color.alphaF());
  }

  /// \brief Метод по установки света вида diffuse.
  void setDiffuseColor(const QColor& color) {
    diffuse =
        QVector4D(color.redF(), color.greenF(), color.blueF(), color.alphaF());
  }

  /// \brief Метод по установки света вида specular.
  void setSpecularColor(const QColor& color) {
    specular =
        QVector4D(color.redF(), color.greenF(), color.blueF(), color.alphaF());
  }

  /// \brief Метод по установки света вида emission.
  void setEmissionColor(const QColor& color) {
    emission =
        QVector4D(color.redF(), color.greenF(), color.blueF(), color.alphaF());
  }

  /// \brief Метод по получению цвета света для материала вида ambient через
  /// пространственные координаты.
  QColor getAmbientQColor() const {
    return QColor::fromRgbF(ambient.x(), ambient.y(), ambient.z(), ambient.w());
  }

  /// \brief Метод по получению цвета света для материала вида diffuse через
  /// пространственные координаты.
  QColor getDiffuseQColor() const {
    return QColor::fromRgbF(diffuse.x(), diffuse.y(), diffuse.z(), diffuse.w());
  }

  /// \brief Метод по получению цвета света для материала вида specular через
  /// пространственные координаты.
  QColor getSpecularQColor() const {
    return QColor::fromRgbF(specular.x(), specular.y(), specular.z(),
                            specular.w());
  }

  /// \brief Метод по получению цвета света для материала вида emission через
  /// пространственные координаты.
  QColor getEmissionQColor() const {
    return QColor::fromRgbF(emission.x(), emission.y(), emission.z(),
                            emission.w());
  }

  /// \brief Функция увеличения величины блеска.
  void increaseShininess() { setShininess(shininess + DEFAULT_SHININESS_STEP); }

  /// \brief Функция уменьшения величины блеска.
  void decreaseShininess() {
    setShininess(
        qMax(DEFAULT_SHININESS_STEP, shininess - DEFAULT_SHININESS_STEP));
  }
};

/// \brief Класс для системы освещения.
class LightingSystem {
 public:
  /// \brief Конструктор класса системы освещения.
  LightingSystem();

  /// \brief Метод по установке главного света.
  void setMainLight(const Light& light) { mainLight_ = light; }

  /// \brief Метод по получению главного света (non-const method).
  Light& getMainLight() { return mainLight_; }

  /// \brief Метод по получению главного света (const method).
  const Light& getMainLight() const { return mainLight_; }

  /// \brief Метод по установке материала.
  void setMaterial(const Material& material) { material_ = material; }

  /// \brief Метод по получению материала (non-const method).
  Material& getMaterial() { return material_; }

  /// \brief Метод по получению материала (const method).
  const Material& getMaterial() const { return material_; }

  /// \brief Метод установки доступности освещения.
  void setLightingEnabled(bool enabled) { lightingEnabled_ = enabled; }

  /// \brief Флаг-статус для проверки установки доступности освещения.
  bool isLightingEnabled() const { return lightingEnabled_; }

  /// \brief Метод установки параметра сглаживания нормалей.
  void setSmoothNormals(bool smooth) { smoothNormals_ = smooth; }

  /// \brief Флаг-статус для проверки установки параметра сглаживания нормалей.
  bool isSmoothNormals() const { return smoothNormals_; }

  /// \brief Метод установки флага показа нормалей.
  void setShowNormals(bool show) { showNormals_ = show; }

  /// \brief Флаг-статус для проверки статуса показа нормалей.
  bool isShowNormals() const { return showNormals_; }

  /// \brief Метод установки длины нормалей.
  void setNormalLength(float length) { normalLength_ = length; }

  /// \brief Флаг-статус для проверки статуса длины нормалей.
  float getNormalLength() const { return normalLength_; }

  /// \brief Функция увеличения длины нормали.
  void increaseNormalLength() {
    setNormalLength(normalLength_ + DEFAULT_LENGHTH_NORMAL_STEP);
  }

  /// \brief Функция уменьшения длины нормали.
  void decreaseNormalLength() {
    setNormalLength(qMax(DEFAULT_LENGHTH_NORMAL_STEP,
                         normalLength_ - DEFAULT_LENGHTH_NORMAL_STEP));
  }

  /// \brief Функция увеличения величины блеска материала.
  void increaseShininess() { material_.increaseShininess(); }

  /// \brief Функция уменьшения величины блеска материала.
  void decreaseShininess() { material_.decreaseShininess(); }

 private:
  Light mainLight_;    ///< Главный свет сцены.
  Material material_;  ///< Материал.
  bool lightingEnabled_;  ///< Флаг включения системы-освещения.
  bool smoothNormals_;  ///< Флаг включения сглаживания нормалей.
  bool showNormals_;  ///< Флаг включения показа нормалей.
  float normalLength_;  ///< Значение длины нормали.
};

/// \brief Модель OBJ: исходные данные и подготовленные буферы для рендера.
/// \details
///  - \c renderVertices содержит пачки по 14 float на каждую вершину
///  треугольника:
///    \c [x,y,z, u,v, nx,ny,nz, r,g,b, b0,b1,b2] (barycentric).
///  - \c renderIndices — индексы, согласованные с \c renderVertices (три на
///  грань).
///  - \c renderEdges — пары индексов для линий каркаса (по 6 на грань).
class ObjModel {
 public:
  static constexpr size_t max_obj_vertices_ =
      1000000;  ///< Максимальное число вершин для отрендера.

  // Исходные данные
  QVector<QVector3D> vertices;  ///< Вектор вершин модели.
  QVector<QVector2D> texCoords;  ///< Вектор координат модели.
  QVector<QVector3D> normals;  ///< Вектор нормалей модели.
  QVector<Face> faces;         ///< Вектор граней модели.
  QVector<Edge> edges;         ///< Вектор рёбер модели.
  QString filePath;            ///< Название файла.

  // Данные для рендера
  QVector<float> renderVertices;
  QVector<unsigned int> renderIndices;
  QVector<unsigned int> renderEdges;

  // Служебные поля
  QSet<QPair<size_t, size_t>> globalUniqueEdges;
  int originalFaceCount = 0;

  // Метаданные/материалы
  QString modelName;
  QString smoothing;
  float smoothingValue{};
  QString group;
  QString mtdlib_file;
  QMap<QString, Material> materials;
  QString currentMaterial;

  // Геттеры
  const QString& getModelName() const { return modelName; }
  const QString& getSmoothing() const { return smoothing; }
  const float& getSmoothingValue() const { return smoothingValue; }
  const QString& getGroup() const { return group; }
  const QString& getMtdlibFile() const { return mtdlib_file; }
  const QMap<QString, Material>& getMaterials() const { return materials; }
  const QString& getCurrentMaterial() const { return currentMaterial; }
  const QVector<QVector3D>& getObjVertices() const { return vertices; }
  const QVector<QVector2D>& getObjTextures() const { return texCoords; }
  const QVector<QVector3D>& getObjNormals() const { return normals; }
  const QVector<Face>& getObjFaces() const { return faces; }
  const QVector<Edge>& getObjEdges() const { return edges; }
  const QVector<float>& getRenderVertices() const { return renderVertices; }
  const QVector<unsigned int>& getRenderIndices() const {
    return renderIndices;
  }

  // Агрегаты
  size_t getTotalVertices() const { return vertices.size(); }
  size_t getTotalTextures() const { return texCoords.size(); }
  size_t getTotalNormals() const { return normals.size(); }
  size_t getTotalFaces() const { return faces.size(); }
  size_t getTotalEdges() const { return edges.size(); }
  size_t getTotalRenderVertices() const { return renderVertices.size(); }
  size_t getTotalRenderIndices() const { return renderIndices.size(); }
  size_t getMaxVertices() const { return max_obj_vertices_; }

  /// \brief Полная очистка модели.
  /// \param preserveMaterials Сохранить ли таблицу материалов/путь к файлу.
  void clear(bool preserveMaterials = false);

  /// \brief Формирует массивы \c renderVertices/\c renderIndices/\c
  /// renderEdges.
  void prepareRenderData();

  /// \brief Размеры AABB (max-min).
  QVector3D calculateBoundingBox() const;

  /// \brief Центрирует модель в окне (сдвиг в минус центр AABB).
  void centerModel();

  /// \brief Масштабирует все вершины.
  void scaleModel(float scale);
};

/// \brief Загрузчик OBJ/MTL в ObjModel.
class ObjLoader {
 public:
  ObjLoader();
  ~ObjLoader();

  /// \brief Загружает из файла .obj (и, при наличии, .mtl).
  static bool loadFromFile(const QString& filename, ObjModel& model);

  /// \brief Загружает из строки с содержимым .obj.
  static bool loadFromString(const QString& objData, ObjModel& model);

  /// \brief Парсит вариант записи вершины грани: "v", "v/vt", "v//vn",
  /// "v/vt/vn". \return Массив индексов (от -1 при отсутствии/ошибке).
  static QVector<int> parseFaceVertex(const QString& vertexStr);

 private:
  // логирование MTL
  static std::ofstream mtl_logFile_;
  static constexpr const char* mtl_logFileName_ = "mtl_parser_logs.txt";

  static bool parseObjData(const QString& data, ObjModel& model,
                           bool log = true);
  static void loadMtlFile(const QString& mtlPath, ObjModel& model);
  static void parseMtlFile(const QString& mtlData, ObjModel& model,
                           bool log = true);
  static void openMtlLogFile();
  static void closeMtlLogFile();
  static void mtlLogger(const std::string& message, bool logEnabled);
};

/// \brief Простейший анализатор геометрии (объединение копланарных граней и
/// т.п.).
class GeometryAnalyzer {
 public:
  struct TrueFace {
    QVector<size_t> vertices;
    QString material;
    QVector3D normal;
  };

  /// \brief Возвращает укрупнённые (возможные quad) «истинные» грани, объединяя
  /// копланарные по материалу.
  static QVector<TrueFace> analyzeFaces(const ObjModel& model);

  /// \brief Считает число уникальных рёбер среди «истинных» граней.
  static int getTrueEdgeCount(const QVector<TrueFace>& trueFaces);

  /// \brief Проверяет, лежат ли точки в одной плоскости в пределах допуска.
  static bool areCoplanar(const QVector<QVector3D>& vertices,
                          float tolerance = 0.001f);

  /// \brief Делят ли две треугольные грани общее ребро.
  static bool shareEdge(const Face& face1, const Face& face2);

  /// \brief Нормаль треугольника по трём точкам (или (0,0,1), если точек < 3).
  static QVector3D calculateFaceNormal(const QVector<QVector3D>& vertices);
};

}  // namespace s21

#endif  // CPP4_3DVIEWER_V2_0_OBJLOADER_OBJLOADER_H_
