#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "shape_objects_editor.h" 
#include <QPainter>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    menuBar()->setStyleSheet("QMenuBar { color: black; }");

    QMenu *fileMenu = menuBar()->addMenu("Файл");
    QAction *exitAction = fileMenu->addAction("Вихід");

    QMenu *shapeMenu = menuBar()->addMenu("Об'єкти");
    QAction *pointAction = shapeMenu->addAction("Крапка");
    QAction *lineAction = shapeMenu->addAction("Лінія");
    QAction *rectAction = shapeMenu->addAction("Прямокутник");
    QAction *ellipseAction = shapeMenu->addAction("Еліпс");

    QMenu *helpMenu = menuBar()->addMenu("Довідка");
    QAction *aboutAction = helpMenu->addAction("Про програму");

    connect(exitAction, &QAction::triggered, this, [this]() {
        close();
    });

    connect(pointAction, &QAction::triggered, this, [this]() {
        setWindowTitle("Крапка");
        shapes.StartPointEditor();
    });
    connect(lineAction, &QAction::triggered, this, [this]() {
        setWindowTitle("Лінія");
        shapes.StartLineEditor();
    });
    connect(rectAction, &QAction::triggered, this, [this]() {
        setWindowTitle("Прямокутник");
        shapes.StartRectEditor();
    });
    connect(ellipseAction, &QAction::triggered, this, [this]() {
        setWindowTitle("Еліпс");
        shapes.StartEllipseEditor();
    });

    connect(aboutAction, &QAction::triggered, this, [this]() {
        QMessageBox::about(this, "Про програму", "123");
    });

    setWindowTitle("Lab2");
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::paintEvent(QPaintEvent *) {

    QPainter painter(this);
    painter.fillRect(rect(), QColor(255, 255, 255));
    shapes.onPaint(painter);

}

void MainWindow::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        shapes.onLBdown(event->position().toPoint());
        update();
    }
}

void MainWindow::mouseMoveEvent(QMouseEvent *event) {
    shapes.onMouseMove(event->position().toPoint());
    update();
}

void MainWindow::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        shapes.onLBup(event->position().toPoint());
        update();
    }
}
