#include "MainWindow.h"
#include <QToolBar>
#include <QAction>
#include <QFileDialog>
#include "FileIO.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    canvas = new Canvas(this);
    canvas->setCommandManager(&cmdMgr);
    setCentralWidget(canvas);

    QToolBar *tb = addToolBar("Tools");
    QAction *openAct = tb->addAction("Open");
    QAction *saveAct = tb->addAction("Save");
    tb->addSeparator();
    QAction *undoAct = tb->addAction("Undo");
    QAction *redoAct = tb->addAction("Redo");

    connect(openAct, &QAction::triggered, this, &MainWindow::openFile);
    connect(saveAct, &QAction::triggered, this, &MainWindow::saveFile);
    connect(undoAct, &QAction::triggered, this, &MainWindow::undo);
    connect(redoAct, &QAction::triggered, this, &MainWindow::redo);
}

void MainWindow::openFile() {
    QString fileName = QFileDialog::getOpenFileName(this, "Open", QString(), "JSON (*.json)");
    if (!fileName.isEmpty()) {
        FileIO::load(fileName, canvas->getShapes());
        canvas->update();
    }
}

void MainWindow::saveFile() {
    QString fileName = QFileDialog::getSaveFileName(this, "Save", QString(), "JSON (*.json)");
    if (!fileName.isEmpty()) {
        FileIO::save(fileName, canvas->getShapes());
    }
}

void MainWindow::undo() {
    cmdMgr.undo();
    canvas->update();
}

void MainWindow::redo() {
    cmdMgr.redo();
    canvas->update();
}
