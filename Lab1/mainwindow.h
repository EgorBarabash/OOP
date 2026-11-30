#ifndef MAINWINDOW_H 
#define MAINWINDOW_H   

#include <QAction>
#include <QLabel>
#include <QMainWindow> 
QT_BEGIN_NAMESPACE                  
namespace Ui { class MainWindow; }  
QT_END_NAMESPACE                    

class MainWindow : public QMainWindow 
{
    Q_OBJECT 

public:
    explicit MainWindow(QWidget *parent = nullptr); 
    ~MainWindow() override; 

private: 
    Ui::MainWindow *ui;
    QLabel *resultLabel;
    QAction *work1Action;
    QAction *work2Action;

private slots: 
    void onWork1();
    void onWork2();
};

#endif 
