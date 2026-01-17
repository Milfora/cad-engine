#ifndef GEOMETRY_H
#define GEOMETRY_H

#include <QPainter>
#include <QJsonObject>

class Geometry {
public:
    virtual ~Geometry() = default;
    virtual void draw(QPainter &p) const = 0;
    virtual void toJson(QJsonObject &obj) const = 0;
    static Geometry* fromJson(const QJsonObject &obj);
};

#endif // GEOMETRY_H
