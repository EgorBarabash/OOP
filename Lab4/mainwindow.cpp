#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include "paint_field.h"
#include <QActionGroup>
#include <QAction>
#include <QDebug>
#include <QIcon>
#include <QToolBar>
#include <QToolButton>
#include <QToolTip>
#include <QHelpEvent>
#include "rect_shape.h"
#include "ellipse_shape.h"
#include "line_shape.h"
#include "point_shape.h"
#include "line_oo_shape.h"
#include "cube_shape.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    paintField = new PaintField(this);
    setCentralWidget(paintField);

    createActions();
    createMenus();
    createToolBar();

    connect(exitAction, &QAction::triggered, this, &MainWindow::onExit);

    connect(pointAction, &QAction::triggered, this, &MainWindow::onPointTool);
    connect(lineAction, &QAction::triggered, this, &MainWindow::onLineTool);
    connect(rectAction, &QAction::triggered, this, &MainWindow::onRectTool);
    connect(ellipseAction, &QAction::triggered, this, &MainWindow::onEllipseTool);
    connect(lineOOAction, &QAction::triggered, this, &MainWindow::onLineOOTool);
    connect(cubeAction, &QAction::triggered, this, &MainWindow::onCubeTool);


    connect(aboutAction, &QAction::triggered, this, &MainWindow::onAbout);

    setWindowTitle("Lab4");
}

void MainWindow::createActions() {
    pointAction = new QAction("Крапка", this);
    pointAction->setCheckable(true);
    pointAction->setIcon(QIcon(":/icons/point.png"));
    pointAction->setToolTip("Крапка");

    lineAction = new QAction("Лінія", this);
    lineAction->setCheckable(true);
    lineAction->setIcon(QIcon(":/icons/line.png"));
    lineAction->setToolTip("Лінія");


    rectAction = new QAction("Прямокутник", this);
    rectAction->setCheckable(true);
    rectAction->setIcon(QIcon(":/icons/rect.png"));
    rectAction->setToolTip("Прямокутник");

    ellipseAction = new QAction("Еліпс", this);
    ellipseAction->setCheckable(true);
    ellipseAction->setIcon(QIcon(":/icons/ellipse.png"));
    ellipseAction->setToolTip("Еліпс");

    lineOOAction = new QAction("Лінія_ОО", this);
    lineOOAction->setCheckable(true);
    lineOOAction->setIcon(QIcon(":/icons/lineoo.png"));
    lineOOAction->setToolTip("Лінія ОО");

    cubeAction = new QAction("Куб", this);
    cubeAction->setCheckable(true);
    cubeAction->setIcon(QIcon(":/icons/cube.png"));
    cubeAction->setToolTip("Куб");

    shapeGroup = new QActionGroup(this);
    shapeGroup->setExclusive(true);
    shapeGroup->addAction(pointAction);
    shapeGroup->addAction(lineAction);
    shapeGroup->addAction(rectAction);
    shapeGroup->addAction(ellipseAction);
    shapeGroup->addAction(lineOOAction);
    shapeGroup->addAction(cubeAction);
}

void MainWindow::createMenus() {
    QMenu *fileMenu = menuBar()->addMenu("Файл");
    exitAction = fileMenu->addAction("Вихід");

    QMenu *shapeMenu = menuBar()->addMenu("Об`єкти");
    shapeMenu->addAction(pointAction);
    shapeMenu->addAction(lineAction);
    shapeMenu->addAction(rectAction);
    shapeMenu->addAction(ellipseAction);
    shapeMenu->addAction(lineOOAction);
    shapeMenu->addAction(cubeAction);

    QMenu *helpMenu = menuBar()->addMenu("Довідка");
    aboutAction = helpMenu->addAction("Про програму");

    connect(shapeMenu, &QMenu::aboutToShow, this, &MainWindow::onInitMenuPopup);

}

void MainWindow::createToolBar() {
    QToolBar *toolBar = addToolBar("Об'єкти");
    toolBar->setToolButtonStyle(Qt::ToolButtonIconOnly);
    toolBar->addAction(pointAction);
    toolBar->addAction(lineAction);
    toolBar->addAction(rectAction);
    toolBar->addAction(ellipseAction);
    toolBar->addAction(lineOOAction);
    toolBar->addAction(cubeAction);

    toolBar->setMovable(false);
    toolBar->widgetForAction(pointAction)->installEventFilter(this);
    toolBar->widgetForAction(lineAction)->installEventFilter(this);
    toolBar->widgetForAction(rectAction)->installEventFilter(this);
    toolBar->widgetForAction(ellipseAction)->installEventFilter(this);
    toolBar->widgetForAction(lineOOAction)->installEventFilter(this);
    toolBar->widgetForAction(cubeAction)->installEventFilter(this);
}

void MainWindow::onPointTool() {
    currentShapeAction = pointAction;
    paintField->Start(new PointShape);
}

void MainWindow::onLineTool() {
    currentShapeAction = lineAction;
    paintField->Start(new LineShape);
}

void MainWindow::onRectTool() {
    currentShapeAction = rectAction;
    paintField->Start(new RectShape);
}

void MainWindow::onEllipseTool() {
    currentShapeAction = ellipseAction;
    paintField->Start(new EllipseShape);
}

void MainWindow::onLineOOTool() {
    currentShapeAction = lineOOAction;
    paintField->Start(new LineOOShape);
}

void MainWindow::onCubeTool() {
    currentShapeAction = cubeAction;
    paintField->Start(new CubeShape);
}

void MainWindow::onExit() {
    close();
}

void MainWindow::onAbout() {
    QMessageBox::about(this, "Про програму", "лаб 4. Барабаш Єгор. Ж=1");
}

void MainWindow::onInitMenuPopup() {
     qDebug() << "about to show";
    if(currentShapeAction != nullptr) {
        currentShapeAction->setChecked(true);
    };
}

QString MainWindow::onNotify(QAction *action) const {
    if (action == pointAction) {
        return "Крапка";
    };
        if (action == lineAction) {
        return "Лінія";
    };
        if (action == rectAction) {
        return "Прямокутник";
    };
        if (action == ellipseAction) {
        return "Еліпс";
    };
    if (action == lineOOAction) {
        return "Лінія ОО";
    };
    if (action == cubeAction) {
        return "Куб";
    };
    return QString();
}

bool MainWindow::eventFilter(QObject *watched, QEvent *event) {
    if(event->type() == QEvent::ToolTip) {
        QToolButton *button = qobject_cast<QToolButton *>(watched);
        if(button != nullptr) {
            QString text = onNotify(button->defaultAction());

            QHelpEvent *helpEvent = static_cast<QHelpEvent *>(event);
            QToolTip::showText(helpEvent->globalPos(), text, button);
            return true;
        }
    }
    return QMainWindow::eventFilter(watched, event);
}

MainWindow::~MainWindow()
{
    delete ui;
}