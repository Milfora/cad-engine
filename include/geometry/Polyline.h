#ifndef POLYLINE_H
#define POLYLINE_H

#include "Geometry.h"
#include <QVector>
#include <QPointF>

class Polyline : public Geometry {
public:
    QVector<QPointF> points;

    void draw(QPainter &p) const override {
        if (points.size() > 1)
            p.drawPolyline(points.constData(), points.size());
    }

    void toJson(QJsonObject &obj) const override {
        obj["type"] = "polyline";
        QJsonArray arr;
        for (const QPointF &pt : points) {
            QJsonObject ptObj;
            ptObj["x"] = pt.x();
            ptObj["y"] = pt.y();
            arr.append(ptObj);
        }
        obj["points"] = arr;
    }
};

#endif // POLYLINE_H
