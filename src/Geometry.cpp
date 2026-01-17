#include "geometry/Geometry.h"
#include "geometry/Line.h"
#include "geometry/Circle.h"
#include "geometry/Polyline.h"
#include "geometry/Text.h"
#include <QJsonArray>

Geometry* Geometry::fromJson(const QJsonObject &obj) {
    QString type = obj["type"].toString();
    if (type == "line") {
        QPointF p1(obj["x1"].toDouble(), obj["y1"].toDouble());
        QPointF p2(obj["x2"].toDouble(), obj["y2"].toDouble());
        return new Line(p1, p2);
    } else if (type == "circle") {
        QPointF c(obj["cx"].toDouble(), obj["cy"].toDouble());
        double r = obj["r"].toDouble();
        return new Circle(c, r);
    } else if (type == "polyline") {
        Polyline *pl = new Polyline();
        QJsonArray arr = obj["points"].toArray();
        for (const QJsonValue &v : arr) {
            QJsonObject pt = v.toObject();
            pl->points.append(QPointF(pt["x"].toDouble(), pt["y"].toDouble()));
        }
        return pl;
    } else if (type == "text") {
        Text *t = new Text();
        t->pos = QPointF(obj["x"].toDouble(), obj["y"].toDouble());
        t->text = obj["text"].toString();
        return t;
    }
    return nullptr;
}
