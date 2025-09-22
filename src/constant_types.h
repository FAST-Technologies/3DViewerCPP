#ifndef CPP4_3DVIEWER_V2_0_CONSTANT_TYPES_H_
#define CPP4_3DVIEWER_V2_0_CONSTANT_TYPES_H_

/// \file
/// \brief Перечисление действий пользователя, используемых контроллером/фасадом
///        для управления моделью и параметрами отображения.

/**
 * \enum UserAction_t
 * \brief Команды, поступающие из UI. Часть значений — геометрические
 *        трансформации, часть — действия UI/рендера.
 *
 * Важно: порядок значений используется во внутренней логике (сигналы/слоты,
 * маппинг в фабрике команд). Не вставляйте новые элементы «в середину» —
 * добавляйте только в конец перечисления.
 */
enum class UserAction_t {
  LoadObj = 0,  ///< Загрузка модели из файла OBJ.

  // Трансформации модели:
  MoveModel_X,    ///< Перемещение по оси X.
  MoveModel_Y,    ///< Перемещение по оси Y.
  MoveModel_Z,    ///< Перемещение по оси Z.
  RotateModel_X,  ///< Поворот вокруг оси X (в градусах).
  RotateModel_Y,  ///< Поворот вокруг оси Y (в градусах).
  RotateModel_Z,  ///< Поворот вокруг оси Z (в градусах).
  ScaleModel,     ///< Равномерный масштаб.

  // Параметры рендера/UI:
  SetBackgroundCol,  ///< Установка цвета фона.
  SetVertexCol,      ///< Установка цвета вершин.
  SetEdgeCol,        ///< Установка цвета рёбер.
  SetEdgeWidth,      ///< Установка толщины рёбер.

  // Вывод:
  TakeScreen,  ///< Сохранение скриншота.
  TakeGif,     ///< Сохранение анимации GIF.

  // Виды камеры (ориентации):
  SetViewFront,  ///< Вид спереди  (в сторону -Z).
  SetViewBack,   ///< Вид сзади    (в сторону +Z).
  SetViewLeft,   ///< Вид слева    (в сторону +X).
  SetViewRight,  ///< Вид справа   (в сторону -X).
  SetViewTop,    ///< Вид сверху   (в сторону -Y).
  SetViewBottom  ///< Вид снизу    (в сторону +Y).
};

namespace s21 {

/// \brief Тип освещения 3D фигуры.
enum class LightType {
  DIRECTIONAL = 0,  ///< Направленный свет.
  POINT = 1,        ///< Точечный свет.
  SPOT = 2          ///< Точечный направленный свет.
};

/// \brief Тип линии рёбер.
enum class LineType {
  SOLID = 0,   ///< Сплошные; скрытые — пунктир.
  DASHED = 1,  ///< Пунктир (все рёбра).
  DOTDASH = 2
};  ///< Штрихпунктир (все рёбра).

/// \brief Тип проекции.
enum class ProjectionType {
  PERSPECTIVE = 0,  ///< Центральная проекция.
  ORTHOGONAL = 1
};  ///< Параллельная проекция.

/// \brief Отображение вершин.
enum class VertexDisplayType {
  NONE = 0,    ///< Не отображать.
  CIRCLE = 1,  ///< Круглые точки.
  SQUARE = 2   ///< Квадратные точки.
};

static constexpr float DEFAULT_VERTEX_SIZE_STEP =
    1.0f;  ///< Шаг размера вершины.
static constexpr float DEFAULT_EDGE_SIZE_STEP = 0.1f;  ///< Шаг толщины ребра.
static constexpr float DEFAULT_MOVE_STEP = 0.5f;     ///< Шаг сдвига.
static constexpr float DEFAULT_ROTATE_STEP = 15.0f;  ///< Шаг поворота.
static constexpr float DEFAULT_SCALE_STEP = 0.1f;  ///< Шаг увеличения масштаба.
static constexpr float DEFAULT_LIGHT_STEP =
    0.1f;  ///< Шаг смещения параметров освещения.
static constexpr float DEFAULT_SHININESS_STEP =
    1.0f;  ///< Шаг увеличения величины блеска.
static constexpr float DEFAULT_LENGHTH_NORMAL_STEP =
    0.01f;  ///< Шаг увеличения длины нормали.
static constexpr float SPEED_STEP =
    0.1f;  ///< Шаг увеличения скорости вращения.

}  // namespace s21

#endif  // CPP4_3DVIEWER_V2_0_CONSTANT_TYPES_H_
