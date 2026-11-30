#ifndef PAINT_FIELD_H
#define PAINT_FIELD_H

#include <QWidget>
#include "shape_objects_editor.h"

class PaintField : public QWidget {
  Q_OBJECT
  
  public:
    explicit PaintField(QWidget *parent = nullptr);

    void startPointEditor();
    void startLineEditor();
    void startRectEditor();
    void startEllipseEditor();


  protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;

  private:
    ShapeObjectsEditor shapes;
};

#endif // PAINT_FIELD_H
