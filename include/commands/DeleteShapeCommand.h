#ifndef DELETESHAPECOMMAND_H
#define DELETESHAPECOMMAND_H

#include "Command.h"
#include "geometry/Geometry.h"
#include <QVector>
#include <memory>

class DeleteShapeCommand : public Command {
public:
    DeleteShapeCommand(QVector<std::unique_ptr<Geometry>> &shapes, int index)
        : shapes(shapes), index(index) {}

    void undo() override {
        shapes.insert(shapes.begin()+index, std::move(shape));
    }

    void redo() override {
        shape = std::move(shapes[index]);
        shapes.erase(shapes.begin()+index);
    }

private:
    QVector<std::unique_ptr<Geometry>> &shapes;
    int index;
    std::unique_ptr<Geometry> shape;
};

#endif // DELETESHAPECOMMAND_H
