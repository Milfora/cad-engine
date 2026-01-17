#ifndef CIRCLE_H
#define CIRCLE_H

#include "Geometry.h"
#include <QPointF>

class Circle : public Geometry {
public:
    Circle() = default;
    Circle(QPointF c, double r) : center(c), radius(r) {}

    void draw(QPainter &p) const override {
        p.drawEllipse(center, radius, radius);
    }

    void toJson(QJsonObject &obj) const override {
        obj["type"] = "circle";
        obj["cx"] = center.x();
        obj["cy"] = center.y();
        obj["r"] = radius;
    }

    QPointF center{0,0};
    double radius{0};
};

#endif // CIRCLE_H
