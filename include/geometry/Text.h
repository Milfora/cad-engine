#ifndef TEXT_H
#define TEXT_H

#include "Geometry.h"
#include <QPointF>
#include <QString>

class Text : public Geometry {
public:
    QString text;
    QPointF pos;

    void draw(QPainter &p) const override {
        p.drawText(pos, text);
    }

    void toJson(QJsonObject &obj) const override {
        obj["type"] = "text";
        obj["x"] = pos.x();
        obj["y"] = pos.y();
        obj["text"] = text;
    }
};

#endif // TEXT_H
