#include "line_shape.h"
#include <QColor>

LineShape::LineShape()  {
    pen = QPen(Qt::black);
    brush = Qt::NoBrush;
}

void LineShape::Show(QPainter &painter)  {
    ApplyStyle(painter);
    painter.drawLine(xs1, ys1, xs2, ys2);
}

Shape* LineShape::Clone() const {
    return new LineShape(*this);
}

QString LineShape::Name() const { return "Лінія"; }
QString LineShape::TypeName() const { return "LineShape"; }