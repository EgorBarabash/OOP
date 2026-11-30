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

void Shape::ApplyStyle(QPainter &painter) const {
    if(rubber) {
        QPen rubberPen;                    
        rubberPen.setStyle(Qt::DashLine);
        rubberPen.setColor(Qt::black);
        rubberPen.setWidth(1);
        painter.setPen(rubberPen);
        painter.setBrush(Qt::NoBrush);
    } else if(selected) {
        painter.setPen(QPen(Qt::red, 3));
        painter.setBrush(Qt::NoBrush);
    } else {
        painter.setPen(pen);
        painter.setBrush(brush);
    }
}

void Shape::SetRubber(bool on) {
    rubber = on;
}

void Shape::SetSelected(bool on) {
    selected = on;
}

void Shape::SetByDrag(QPoint start, QPoint cur) {
    Set(start.x(), start.y(), cur.x(), cur.y());
}