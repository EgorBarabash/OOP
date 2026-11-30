#ifndef RECT_SHAPE_H
#define RECT_SHAPE_H

#include "shape.h"

class RectShape :  public virtual Shape {
  public:
    void Show(QPainter &painter) override;
    RectShape();
    Shape* Clone() const override;

    QString Name() const override;
    QString TypeName() const override;

};

#endif // RECT_SHAPE_H
