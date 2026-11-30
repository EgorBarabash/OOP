#ifndef PAINT_FIELD_H
#define PAINT_FIELD_H

#include <QWidget>

class Shape;

class PaintField : public QWidget {
  Q_OBJECT
  
  public:
    explicit PaintField(QWidget *parent = nullptr);

    void Start(Shape *shape);

  protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;

  private:

};

#endif // PAINT_FIELD_H
