#ifndef MY_TABLE_H
#define MY_TABLE_H

#include <QDialog>

class QTableWidget;

class MyTable : public QDialog {
  Q_OBJECT
  
  public:
    explicit MyTable(QWidget *parent = nullptr);
    void Add(const QString &name, int x1, int y1, int x2, int y2);
    void Remove(int row);

  private:
    QTableWidget *grid = nullptr;
    void RequestDelete();

  signals:
    void rowSelected(int index);
    void rowDeleteRequested(int index);
};

#endif // MY_TABLE_H
