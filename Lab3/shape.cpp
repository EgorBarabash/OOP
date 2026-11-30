#include "shape.h"
#include <QColor>
#include <QPoint>
#include <QRect>
#include <QPainter>

void Shape::Set(int x1, int y1, int x2, int y2) {
    xs1 = x1;
    ys1 = y1;
    xs2 = x2;
    ys2 = y2;
}

QRect Shape::Bounds() const {
    return QRect(QPoint(xs1, ys1), QPoint(xs2, ys2)).normalized();
}

void RectShape::Show(QPainter &painter) const {
    painter.setPen(QColor(0, 0, 0));
    painter.setBrush( QColor(173, 216, 230));
    painter.drawRect(Bounds());
}

void EllipseShape::Show(QPainter &painter) const {
    painter.setPen(QColor(0, 0, 0));
    painter.setBrush(Qt::NoBrush);
    painter.drawEllipse(Bounds());
}

void LineShape::Show(QPainter &painter) const {
    painter.setPen(QColor(0, 0, 0));
    painter.drawLine(xs1, ys1, xs2, ys2);
}

void PointShape::Show(QPainter &painter) const {
    painter.setPen(QColor(0, 0, 0));
    painter.setBrush(Qt::NoBrush);
    painter.drawPoint(xs1, ys1);
}