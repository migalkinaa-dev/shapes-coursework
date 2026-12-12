#pragma once

#include <QString>

// Типы фигур, которые можно добавить на сцену.
// Строковое представление хранится в базе и показывается в таблице.
enum class ShapeType { Rectangle, Ellipse, Polygon };

inline QString shapeTypeToString(ShapeType type) {
    switch (type) {
        case ShapeType::Rectangle: return "Прямоугольник";
        case ShapeType::Ellipse: return "Эллипс";
        case ShapeType::Polygon: return "Многоугольник";
    }
    return "";
}

inline ShapeType shapeTypeFromString(const QString& str) {
    if (str == "Эллипс") return ShapeType::Ellipse;
    if (str == "Многоугольник") return ShapeType::Polygon;
    return ShapeType::Rectangle;
}

inline QStringList allShapeTypes() {
    return {"Прямоугольник", "Эллипс", "Многоугольник"};
}
