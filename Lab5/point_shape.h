#ifndef POINT_SHAPE_H
#define POINT_SHAPE_H

#include "shape.h"

class PointShape : public virtual Shape {

  public:
    void Show(QPainter &painter) override;
    PointShape();

    void SetByDrag(QPoint start, QPoint cur) override;
    Shape* Clone() const override;

    QString Name() const override;
    QString TypeName() const override;
};

#endif // POINT_SHAPE_H
