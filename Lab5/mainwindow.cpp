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
#include "my_table.h"
#include "shape.h"
#include "shape_file.h"
#include "shape_factory.h"
#include <QFileDialog>
#include <QCoreApplication>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    paintField = new PaintField(this);
    setCentralWidget(paintField);

    table = new MyTable(this);

     ShapeFactory::Register(new PointShape);
    ShapeFactory::Register(new LineShape);
    ShapeFactory::Register(new RectShape);
    ShapeFactory::Register(new EllipseShape);
    ShapeFactory::Register(new LineOOShape);
    ShapeFactory::Register(new CubeShape);

    createActions();
    createMenus();
    createToolBar();

    ShapeFile::Clear();

    connect(exitAction, &QAction::triggered, this, &MainWindow::onExit);
    connect(openAction, &QAction::triggered, this, &MainWindow::onOpen);

    connect(pointAction, &QAction::triggered, this, &MainWindow::onPointTool);
    connect(lineAction, &QAction::triggered, this, &MainWindow::onLineTool);
    connect(rectAction, &QAction::triggered, this, &MainWindow::onRectTool);
    connect(ellipseAction, &QAction::triggered, this, &MainWindow::onEllipseTool);
    connect(lineOOAction, &QAction::triggered, this, &MainWindow::onLineOOTool);
    connect(cubeAction, &QAction::triggered, this, &MainWindow::onCubeTool);

    connect(tableAction, &QAction::toggled, this, &MainWindow::onTableToggled);
    connect(table, &QDialog::finished, this, [this] { tableAction -> setChecked(false); });
    connect(table, &MyTable::rowSelected, paintField, &PaintField::Select);
    connect(table, &MyTable::rowDeleteRequested, this, &MainWindow::onRowDeleteRequested);

    connect(aboutAction, &QAction::triggered, this, &MainWindow::onAbout);

    connect(paintField, &PaintField::shapeAdded, this, &MainWindow::onShapeAdded);

    setWindowTitle("Lab5");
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

    tableAction = new QAction("Таблиця", this);
    tableAction->setCheckable(true);
}

void MainWindow::createMenus() {
    QMenu *fileMenu = menuBar()->addMenu("Файл");
    openAction = fileMenu->addAction("Відкрити");
    fileMenu->addSeparator();
    exitAction = fileMenu->addAction("Вихід");

    QMenu *shapeMenu = menuBar()->addMenu("Об`єкти");
    shapeMenu->addAction(pointAction);
    shapeMenu->addAction(lineAction);
    shapeMenu->addAction(rectAction);
    shapeMenu->addAction(ellipseAction);
    shapeMenu->addAction(lineOOAction);
    shapeMenu->addAction(cubeAction);

    QMenu *viewMenu = menuBar()->addMenu("Вигляд");
    viewMenu->addAction(tableAction);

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
    QMessageBox::about(this, "Про програму", "лаб 5. Барабаш Єгор. Ж=1");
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

void MainWindow::onTableToggled(bool checked) {
    if(checked) {
        table->show();
    } else {
        table->hide();
    }
}

void MainWindow::onShapeAdded(const Shape *shape) {
    table->Add(shape->Name(), shape->X1(), shape->Y1(), shape->X2(), shape->Y2());
    ShapeFile::Append(shape);
}

void MainWindow::onRowDeleteRequested(int index) {
    if(paintField->Remove(index)) {
        table->Remove(index);
    }
}

void MainWindow::onOpen() {
    QString path = QFileDialog::getOpenFileName(
        this,
        "Відкрити",
        QCoreApplication::applicationDirPath(),
        "Текстові файли (*.txt)");

    if (path.isEmpty()) {
        return;
    }

    QList<Shape*> shapes = ShapeFile::Load(path);
    paintField->AddShapes(shapes);
}

MainWindow::~MainWindow()
{
     ShapeFactory::Clear();
    delete ui;
}