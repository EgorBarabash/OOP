#ifndef LINE_OO_SHAPE_H
#define LINE_OO_SHAPE_H

#include "line_shape.h"
#include "ellipse_shape.h"

class LineOOShape : public LineShape, public EllipseShape {
  public:
    LineOOShape();
    
    void Show(QPainter &painter) override;
    Shape *Clone() const override;

    void SetByDrag(QPoint start, QPoint cur) override;
    QString Name() const override;
    QString TypeName() const override;
};

#endif // LINE_OO_SHAPE_H