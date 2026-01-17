#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "Canvas.h"
#include "commands/CommandManager.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void openFile();
    void saveFile();
    void undo();
    void redo();

private:
    Canvas *canvas;
    CommandManager cmdMgr;
};

#endif // MAINWINDOW_H
