#ifndef ELLIPSE_SHAPE_H
#define ELLIPSE_SHAPE_H

#include "shape.h"

class EllipseShape : public virtual Shape {

  public:
    void Show(QPainter &painter) override;
    EllipseShape();

    void SetByDrag(QPoint start, QPoint cur) override;
    Shape* Clone() const override;
};

#endif // ELLIPSE_SHAPE_H
