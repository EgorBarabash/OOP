#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPaintEvent>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class PaintField;
class QAction;
class QActionGroup;
class MyTable;
class Shape;

class MainWindow : public QMainWindow
{
    Q_OBJECT

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    Ui::MainWindow *ui;
    PaintField *paintField;
    QAction *pointAction = nullptr;
    QAction *lineAction = nullptr;
    QAction *rectAction = nullptr;
    QAction *ellipseAction = nullptr;
    QAction *lineOOAction = nullptr;
    QAction *cubeAction = nullptr;

    QActionGroup *shapeGroup = nullptr;

    QAction *exitAction = nullptr;
    QAction *openAction = nullptr;
    QAction *aboutAction = nullptr;

    QAction *currentShapeAction = nullptr;

    QString onNotify(QAction *action) const;

    MyTable *table = nullptr;
    QAction *tableAction = nullptr;

    void createActions();
    void createMenus();
    void createToolBar();

private slots:
    void onPointTool();
    void onLineTool();
    void onRectTool();
    void onEllipseTool();
    void onLineOOTool();
    void onCubeTool();
    void onExit();
    void onOpen();
    void onAbout();
    void onInitMenuPopup();

    void onTableToggled(bool checked);
    void onShapeAdded(const Shape *shape);

    void onRowDeleteRequested(int index);

};
#endif // MAINWINDOW_H
