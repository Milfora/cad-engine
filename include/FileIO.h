#ifndef FILEIO_H
#define FILEIO_H

#include <QVector>
#include <memory>
#include "geometry/Geometry.h"

namespace FileIO {
    bool save(const QString &path, const QVector<std::unique_ptr<Geometry>> &shapes);
    bool load(const QString &path, QVector<std::unique_ptr<Geometry>> &shapes);
}

#endif // FILEIO_H
