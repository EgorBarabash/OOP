#include "cube_shape.h"

CubeShape::CubeShape()  {
  pen = QPen(QColor(128, 0, 0), 2);
  brush = Qt::NoBrush;
}

void CubeShape::Show(QPainter &painter)  {
  int lxs1 = xs1;
  int lys1 = ys1;
  int lxs2 = xs2;
  int lys2 = ys2;

  QRect front = Bounds();
  int d = front.width() / 3;
  QRect back = front.translated(d, -d);

  Set(front.left(), front.top(), front.right(), front.bottom());
  RectShape::Show(painter);

  Set(back.left(), back.top(), back.right(), back.bottom());
  RectShape::Show(painter);

  auto edge = [&](QPoint a, QPoint b) {
    Set(a.x(), a.y(), b.x(), b.y());
    LineShape::Show(painter);
  };
  edge(front.topLeft(), back.topLeft());
  edge(front.topRight(), back.topRight());
  edge(front.bottomLeft(), back.bottomLeft());
  edge(front.bottomRight(), back.bottomRight());

  Set(lxs1, lys1, lxs2, lys2);
}

Shape* CubeShape::Clone() const {
  return new CubeShape(*this);
}

QString CubeShape::Name() const { return "Куб"; }
QString CubeShape::TypeName() const { return "CubeShape"; }