#ifndef CUBE_SHAPE_H
#define CUBE_SHAPE_H

#include "line_shape.h"
#include "rect_shape.h"

class CubeShape : public LineShape, public RectShape {
  public:
    CubeShape();

    void Show(QPainter &painter) override;
    Shape *Clone() const override;
    QString Name() const override;
    QString TypeName() const override;
};

#endif // CUBE_SHAPE_H
