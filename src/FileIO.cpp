#include "geometry/Geometry.h"
#include "FileIO.h"
#include <QJsonDocument>
#include <QJsonArray>
#include <QFile>

using namespace FileIO;

bool FileIO::save(const QString &path, const QVector<std::unique_ptr<Geometry>> &shapes) {
    QJsonArray arr;
    for (const auto &s : shapes) {
        QJsonObject obj;
        s->toJson(obj);
        arr.append(obj);
    }
    QJsonDocument doc(arr);
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly)) return false;
    file.write(doc.toJson());
    return true;
}

bool FileIO::load(const QString &path, QVector<std::unique_ptr<Geometry>> &shapes) {
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) return false;
    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    if (!doc.isArray()) return false;
    shapes.clear();
    QJsonArray arr = doc.array();
    for (const QJsonValue &val : arr) {
        QJsonObject obj = val.toObject();
        Geometry *g = Geometry::fromJson(obj);
        if (g) shapes.push_back(std::unique_ptr<Geometry>(g));
    }
    return true;
}
