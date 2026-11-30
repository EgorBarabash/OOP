#include "line_oo_shape.h"

LineOOShape::LineOOShape()  {
  pen = QPen(QColor(0, 0, 128), 2);
  brush = Qt::green;
          
}

void LineOOShape::Show(QPainter &painter)  {
  const int radius = 5;

  int lxs1 = xs1;
  int lys1 = ys1;
  int lxs2 = xs2;
  int lys2 = ys2;

  LineShape::Show(painter);

  Set(lxs1 - radius, lys1 - radius, lxs1 + radius, lys1 + radius);

  EllipseShape::Show(painter);

  Set(lxs2 - radius, lys2 - radius, lxs2 + radius, lys2 + radius);

  EllipseShape::Show(painter);

  Set(lxs1, lys1, lxs2, lys2);

}

Shape* LineOOShape::Clone() const {
    return new LineOOShape(*this);
}

void LineOOShape::SetByDrag(QPoint start,QPoint cur) {
   Shape::SetByDrag(start, cur);
}

QString LineOOShape::Name() const { return "Лінія_ОО"; }
QString LineOOShape::TypeName() const { return "LineOOShape"; }