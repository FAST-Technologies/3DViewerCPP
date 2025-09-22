#ifndef CPP4_3DVIEWER_V2_0_SETTINGS_STORE_SETTINGS_STORE_H_
#define CPP4_3DVIEWER_V2_0_SETTINGS_STORE_SETTINGS_STORE_H_

/// \file
/// \brief Хранение/восстановление пользовательских настроек UI через QSettings.

#include <QColor>
#include <QSettings>
#include <QVariant>
#include <QVector3D>

#include "../constant_types.h"

namespace s21 {

/// \brief Структура, хранящая в себе инициализированные значения UI настроек.
struct UiSettings {
  // Общие настройки
  QColor background = QColor(255, 255, 255, 255);
  QVector3D edgeColor = {1.0f, 0.0f, 0.0f};
  QVector3D vertexColor = {0.0f, 0.0f, 1.0f};
  float edgeThickness = 1.0f;
  float vertexSize = 5.0f;
  float rotationSpeed = 1.0f;
  int lineType = 0;
  int projectionType = 0;
  int vertexDisplayType = 0;
  bool wireframe = false;
  bool twoSidedRendering = false;

  // Настройки освещения
  bool lightingEnabled = true;
  int lightType = 0;
  QVector3D lightPosition = {2.0f, 4.0f, 2.0f};
  QVector3D lightDirection = {-0.2f, -1.0f, -0.3f};
  QColor lightAmbient = QColor::fromRgbF(0.2f, 0.2f, 0.2f);
  QColor lightDiffuse = QColor::fromRgbF(0.8f, 0.8f, 0.8f);
  QColor lightSpecular = QColor::fromRgbF(1.0f, 1.0f, 1.0f);
  float lightConstant = 1.0f;
  float lightLinear = 0.07f;
  float lightQuadratic = 0.017f;
  float lightCutOff = 12.5f;
  float lightOuterCutOff = 17.5f;

  // Настройки материала
  QColor materialAmbient = QColor::fromRgbF(0.2f, 0.2f, 0.2f);
  QColor materialDiffuse = QColor::fromRgbF(0.7f, 0.7f, 0.7f);
  QColor materialSpecular = QColor::fromRgbF(0.5f, 0.5f, 0.5f);
  float materialShininess = 32.0f;

  // Настройки нормалей
  bool smoothNormals = true;
  bool showNormals = false;
  float normalLength = 0.1f;
};

/// \brief Класс для хранения установленных ранее настроек.
class SettingsStore {
 public:
  /// \brief Статичный метод загрузки ранее установленных настроек.
  static UiSettings load() {
    QSettings s;
    UiSettings u;
    s.beginGroup("render");
    u.background = s.value("background", u.background).value<QColor>();
    u.edgeColor = s.value("edgeColor", QVariant::fromValue(u.edgeColor))
                      .value<QVector3D>();
    u.vertexColor = s.value("vertexColor", QVariant::fromValue(u.vertexColor))
                        .value<QVector3D>();
    u.edgeThickness = s.value("edgeThickness", u.edgeThickness).toFloat();
    u.vertexSize = s.value("vertexSize", u.vertexSize).toFloat();
    u.rotationSpeed = s.value("rotationSpeed", u.rotationSpeed).toFloat();
    u.lineType = s.value("lineType", u.lineType).toInt();
    u.projectionType = s.value("projectionType", u.projectionType).toInt();
    u.vertexDisplayType =
        s.value("vertexDisplayType", u.vertexDisplayType).toInt();
    u.wireframe = s.value("wireframe", u.wireframe).toBool();
    u.twoSidedRendering =
        s.value("twoSidedRendering", u.twoSidedRendering).toBool();
    u.lightingEnabled = s.value("lightingEnabled", u.lightingEnabled).toBool();
    u.lightType = s.value("lightType", u.lightType).toInt();
    u.lightPosition =
        s.value("lightPosition", QVariant::fromValue(u.lightPosition))
            .value<QVector3D>();
    u.lightDirection =
        s.value("lightDirection", QVariant::fromValue(u.lightDirection))
            .value<QVector3D>();
    u.lightAmbient = s.value("lightAmbient", u.lightAmbient).value<QColor>();
    u.lightDiffuse = s.value("lightDiffuse", u.lightDiffuse).value<QColor>();
    u.lightSpecular = s.value("lightSpecular", u.lightSpecular).value<QColor>();
    u.lightConstant = s.value("lightConstant", u.lightConstant).toFloat();
    u.lightLinear = s.value("lightLinear", u.lightLinear).toFloat();
    u.lightQuadratic = s.value("lightQuadratic", u.lightQuadratic).toFloat();
    u.lightCutOff = s.value("lightCutOff", u.lightCutOff).toFloat();
    u.lightOuterCutOff =
        s.value("lightOuterCutOff", u.lightOuterCutOff).toFloat();
    u.materialAmbient =
        s.value("materialAmbient", u.materialAmbient).value<QColor>();
    u.materialDiffuse =
        s.value("materialDiffuse", u.materialDiffuse).value<QColor>();
    u.materialSpecular =
        s.value("materialSpecular", u.materialSpecular).value<QColor>();
    u.materialShininess =
        s.value("materialShininess", u.materialShininess).toFloat();
    u.smoothNormals = s.value("smoothNormals", u.smoothNormals).toBool();
    u.showNormals = s.value("showNormals", u.showNormals).toBool();
    u.normalLength = s.value("normalLength", u.normalLength).toFloat();
    s.endGroup();
    return u;
  }

  /// \brief Статичный метод сохранения ранее установленных настроек.
  static void save(const UiSettings& u) {
    QSettings s;
    s.beginGroup("render");
    s.setValue("background", u.background);
    s.setValue("edgeColor", QVariant::fromValue(u.edgeColor));
    s.setValue("vertexColor", QVariant::fromValue(u.vertexColor));
    s.setValue("edgeThickness", u.edgeThickness);
    s.setValue("vertexSize", u.vertexSize);
    s.setValue("rotationSpeed", u.rotationSpeed);
    s.setValue("lineType", u.lineType);
    s.setValue("projectionType", u.projectionType);
    s.setValue("vertexDisplayType", u.vertexDisplayType);
    s.setValue("wireframe", u.wireframe);
    s.setValue("twoSidedRendering", u.twoSidedRendering);
    s.setValue("lightingEnabled", u.lightingEnabled);
    s.setValue("lightType", u.lightType);
    s.setValue("lightPosition", QVariant::fromValue(u.lightPosition));
    s.setValue("lightDirection", QVariant::fromValue(u.lightDirection));
    s.setValue("lightAmbient", u.lightAmbient);
    s.setValue("lightDiffuse", u.lightDiffuse);
    s.setValue("lightSpecular", u.lightSpecular);
    s.setValue("lightConstant", u.lightConstant);
    s.setValue("lightLinear", u.lightLinear);
    s.setValue("lightQuadratic", u.lightQuadratic);
    s.setValue("lightCutOff", u.lightCutOff);
    s.setValue("lightOuterCutOff", u.lightOuterCutOff);
    s.setValue("materialAmbient", u.materialAmbient);
    s.setValue("materialDiffuse", u.materialDiffuse);
    s.setValue("materialSpecular", u.materialSpecular);
    s.setValue("materialShininess", u.materialShininess);
    s.setValue("smoothNormals", u.smoothNormals);
    s.setValue("showNormals", u.showNormals);
    s.setValue("normalLength", u.normalLength);
    s.endGroup();
  }
};

}  // namespace s21

#endif  // CPP4_3DVIEWER_V2_0_SETTINGS_STORE_SETTINGS_STORE_H_
