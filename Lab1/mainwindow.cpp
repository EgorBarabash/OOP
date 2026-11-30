#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QMenuBar>
#include <QMessageBox>

#include "module1.h"
#include "module2.h"
#include "module3.h"
#include "utils.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    resultLabel = new QLabel("text", this);
    resultLabel->setAlignment(Qt::AlignCenter);
    setCentralWidget(resultLabel);

    work1Action = menuBar()->addAction("Робота 1");
    connect(work1Action, &QAction::triggered, this, &MainWindow::onWork1);

    work2Action = menuBar()->addAction("Робота 2");
    connect(work2Action, &QAction::triggered, this, &MainWindow::onWork2);
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::onWork1()
{
    int v = FUNC_WORK1(this);
    if (v != 0) {
        resultLabel->setText(QString::number(v));
    }
}

void MainWindow::onWork2()
{
    while(true) {
        int result2 = FUNC_WORK2(this);
        if(result2 != RESULT_NEXT) {
            return;
        }
        int result3 = FUNC_WORK3(this);
        if(result3 == RESULT_PREV) {
            continue;
        }
        if(result3 == RESULT_OK) {
            resultLabel->setText("Робота2: виконано");
            
        }
        return;
    }
}