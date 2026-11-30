#include "ellipse_shape.h"
#include <QColor>

EllipseShape::EllipseShape()  {
    pen = QPen(Qt::black);
    brush = Qt::NoBrush;
}

void EllipseShape::Show(QPainter &painter) {
    ApplyStyle(painter);
    painter.drawEllipse(Bounds());
}

void EllipseShape::SetByDrag(QPoint start, QPoint cur) {
    QPoint opposite = 2 * start - cur;

    Set(opposite.x(), opposite.y(), cur.x(), cur.y());
}

Shape* EllipseShape::Clone() const {
    return new EllipseShape(*this);
}

QString EllipseShape::Name() const { return "Еліпс"; }
QString EllipseShape::TypeName() const { return "EllipseShape"; }