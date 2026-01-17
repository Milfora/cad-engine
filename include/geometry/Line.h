#ifndef LINE_H
#define LINE_H

#include "Geometry.h"
#include <QPointF>

class Line : public Geometry {
public:
    Line() = default;
    Line(QPointF a, QPointF b) : p1(a), p2(b) {}

    void draw(QPainter &p) const override {
        p.drawLine(p1, p2);
    }

    void toJson(QJsonObject &obj) const override {
        obj["type"] = "line";
        obj["x1"] = p1.x();
        obj["y1"] = p1.y();
        obj["x2"] = p2.x();
        obj["y2"] = p2.y();
    }

    QPointF p1, p2;
};

#endif // LINE_H
