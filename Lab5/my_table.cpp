#include "my_table.h"
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>
#include <QAbstractItemView>
#include <QStringList>
#include <QPushButton>
#include <QShortcut>
#include <QKeySequence>

MyTable::MyTable(QWidget *parent) : QDialog(parent) {
  
  setWindowTitle("Таблиця");
  resize(450, 300);

  grid = new QTableWidget(0, 5, this);
  grid->setHorizontalHeaderLabels({"Назва", "x1", "y1", "x2", "y2"});
  grid->setEditTriggers(QAbstractItemView::NoEditTriggers);
  grid->setSelectionBehavior(QAbstractItemView::SelectRows);
  grid->setSelectionMode(QAbstractItemView::SingleSelection);

  auto *layout = new QVBoxLayout(this);
  layout->addWidget(grid);

  auto *btn = new QPushButton("Видалити", this);
  btn->setAutoDefault(false);
  layout->addWidget(btn);

  connect(btn, &QPushButton::clicked, this, &MyTable::RequestDelete);

  auto *del = new QShortcut(QKeySequence::Delete, this);

  connect(del, &QShortcut::activated, this, &MyTable::RequestDelete);

  connect(grid, &QTableWidget::currentCellChanged, this, [this](int cur, int, int prev, int) {
    if(cur != prev && cur >= 0) {
      emit rowSelected(cur);
    }
  });

}

void MyTable::Add(const QString &name, int x1, int y1, int x2, int y2) {
  int row = grid->rowCount();
  grid->insertRow(row);

  grid->setItem(row, 0, new QTableWidgetItem(name));
  grid->setItem(row, 1, new QTableWidgetItem(QString::number(x1)));
  grid->setItem(row, 2, new QTableWidgetItem(QString::number(y1)));
  grid->setItem(row, 3, new QTableWidgetItem(QString::number(x2)));
  grid->setItem(row, 4, new QTableWidgetItem(QString::number(y2)));

  grid->scrollToBottom();
}



void MyTable::Remove(int row) {
  if(row >= 0 && row < grid->rowCount()) {
    grid->removeRow(row);
  }
}

void MyTable::RequestDelete() {
  int row = grid->currentRow();

  if(row >= 0) {
    emit rowDeleteRequested(row);
  }
}