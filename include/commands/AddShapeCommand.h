#ifndef ADDSHAPECOMMAND_H
#define ADDSHAPECOMMAND_H

#include "Command.h"
#include "geometry/Geometry.h"
#include <QVector>
#include <memory>

class AddShapeCommand : public Command {
public:
    AddShapeCommand(QVector<std::unique_ptr<Geometry>> &shapes,
                    std::unique_ptr<Geometry> shape)
        : shapes(shapes), shape(std::move(shape)) {}

    void undo() override {
        if (added) {
            shape = std::move(shapes.back());
            shapes.pop_back();
            added = false;
        }
    }

    void redo() override {
        if (!added) {
            shapes.push_back(std::move(shape));
            added = true;
        }
    }

private:
    QVector<std::unique_ptr<Geometry>> &shapes;
    std::unique_ptr<Geometry> shape;
    bool added{false};
};

#endif // ADDSHAPECOMMAND_H
