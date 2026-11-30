#include "editor.h"
#include "shape.h"

// QPoint operator*(int k, const QPoint &p){
//   return QPoint(k * p.x(), k * p.y());
// }

namespace {
  QRect FromCenter(QPoint center, QPoint corner) {
    QPoint opposite = 2 * center - corner;
    return QRect(opposite, corner).normalized();
  }
}


QPen ShapeEditor::RubberPen() {
    QPen pen;
    pen.setStyle(Qt::SolidLine);
    pen.setColor(Qt::blue);
    pen.setWidth(1);
    return pen;
}

void ShapeEditor::onLBdown(QPoint pos) {
    start = pos;
    current = pos;
    dragging = true;
}

void ShapeEditor::onMouseMove(QPoint pos) {
    if (dragging) {
        current = pos;
    }
}

Shape *PointEditor::onLBup(QPoint pos) {
    if (!dragging) {
        return nullptr;
    }
    dragging = false;
    current = pos;
    Shape *shape = new PointShape();

    shape->Set(pos.x(), pos.y(), pos.x(), pos.y());
    return shape;
}

Shape *LineEditor::onLBup(QPoint pos) {
    if (!dragging) {
        return nullptr;
    }
    dragging = false;
    current = pos;
    Shape *shape = new LineShape();
    shape->Set(start.x(), start.y(), current.x(), current.y());
    return shape;
}

Shape *EllipseEditor::onLBup(QPoint pos) {
    if (!dragging) {
        return nullptr;
    }
    dragging = false;
    current = pos;
    QRect r = FromCenter(start, current);
    Shape *shape = new EllipseShape();
    shape->Set(r.left(), r.top(), r.right(), r.bottom());
    return shape;
}

Shape *RectEditor::onLBup(QPoint pos) {
  if (!dragging) {
        return nullptr;
    }
    dragging = false;
    current = pos;
    Shape *shape = new RectShape();
    shape->Set(start.x(), start.y(), current.x(), current.y());
    return shape;
}

void PointEditor::onPaint(QPainter &) const {}

void LineEditor::onPaint(QPainter &painter) const {
    if (!dragging) {
        return;
    }

    painter.setPen(RubberPen());
    painter.drawLine(start, current);
}

void EllipseEditor::onPaint(QPainter &painter) const {
    if (!dragging) {
        return;
    }

    painter.setPen(RubberPen());
    painter.setBrush(Qt::NoBrush);
    painter.drawEllipse(FromCenter(start, current));
}

void RectEditor::onPaint(QPainter &painter) const {
    if (!dragging) {
        return;
    }

    painter.setPen(RubberPen());
    painter.setBrush(Qt::NoBrush);
    painter.drawRect(QRect(start, current).normalized());
}