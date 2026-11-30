#include "point_shape.h"
#include <QColor>


PointShape::PointShape()  {
        pen = QPen(Qt::black);
        brush = Qt::NoBrush;    
}

void PointShape::Show(QPainter &painter) {
    ApplyStyle(painter);
    painter.drawPoint(xs1, ys1);
}

void PointShape::SetByDrag(QPoint start, QPoint cur) {
    Set(cur.x(), cur.y(), cur.x(), cur.y());
}

Shape* PointShape::Clone() const {
    return new PointShape(*this);
}

QString PointShape::Name() const { return "Крапка"; }
QString PointShape::TypeName() const { return "PointShape"; }