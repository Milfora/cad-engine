#include "Canvas.h"
#include "geometry/Line.h"
#include "commands/AddShapeCommand.h"
#include <QPainter>
#include <QMouseEvent>

Canvas::Canvas(QWidget *parent) : QWidget(parent) {}

void Canvas::paintEvent(QPaintEvent *) {
    QPainter p(this);
    p.fillRect(rect(), Qt::white);
    for (const auto &s : shapes) {
        s->draw(p);
    }
    if (drawingLine) {
        p.setPen(Qt::DashLine);
        p.drawLine(startPoint, currentPoint);
    }
}

void Canvas::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        startPoint = event->pos();
        drawingLine = true;
        currentPoint = startPoint;
    }
}

void Canvas::mouseReleaseEvent(QMouseEvent *event) {
    if (drawingLine && event->button() == Qt::LeftButton) {
        drawingLine = false;
        std::unique_ptr<Geometry> line = std::make_unique<Line>(startPoint, event->pos());
        if (cmdMgr) {
            cmdMgr->execute(std::make_unique<AddShapeCommand>(shapes, std::move(line)));
        } else {
            shapes.push_back(std::move(line));
        }
        update();
    }
}

void Canvas::mouseMoveEvent(QMouseEvent *event) {
    if (drawingLine) {
        currentPoint = event->pos();
        update();
    }
}
