#include "rect_shape.h"
#include <QColor>

RectShape::RectShape()  {
    brush = QBrush(QColor(173, 216, 230));
}

void RectShape::Show(QPainter &painter) {
    ApplyStyle(painter);
    painter.drawRect(Bounds());
}

Shape* RectShape::Clone() const {
    return new RectShape(*this);
}

QString RectShape::Name() const { return "Прямокутник"; }
QString RectShape::TypeName() const { return "RectShape"; }