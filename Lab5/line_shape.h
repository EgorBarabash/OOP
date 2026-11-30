#ifndef LINE_SHAPE_H
#define LINE_SHAPE_H

#include "shape.h"

class LineShape : public virtual Shape {

  public:
    void Show(QPainter &painter) override;
    LineShape();

    Shape* Clone() const override;
    QString Name() const override;
    QString TypeName() const override;
};

#endif // LINE_SHAPE_H
