#ifndef CANVAS_H
#define CANVAS_H

#include <QWidget>
#include <QVector>
#include <memory>
#include "geometry/Geometry.h"
#include "commands/CommandManager.h"

class Canvas : public QWidget {
    Q_OBJECT
public:
    explicit Canvas(QWidget *parent = nullptr);
    QSize minimumSizeHint() const override { return QSize(400, 400); }

    void setCommandManager(CommandManager *mgr) { cmdMgr = mgr; }
    QVector<std::unique_ptr<Geometry>>& getShapes() { return shapes; }

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;

private:
    QVector<std::unique_ptr<Geometry>> shapes;
    CommandManager *cmdMgr{nullptr};
    QPointF startPoint;
    bool drawingLine{false};
    QPointF currentPoint;
};

#endif // CANVAS_H
