#include "paint_field.h"
#include <QPainter>
#include <QMouseEvent>
#include "my_editor.h"

static MyEditor ED;

void PaintField::Start(Shape *shape) {
    ED.Start(shape);
}

PaintField::PaintField(QWidget *parent) : QWidget(parent) {
}

void PaintField::paintEvent(QPaintEvent *) {

    QPainter painter(this);
    painter.fillRect(rect(), QColor(255,255,255));
    ED.OnPaint(painter);

}

void PaintField::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        ED.OnLBdown(event->position().toPoint());
        update();
    }
}

void PaintField::mouseMoveEvent(QMouseEvent *event) {
    ED.OnMouseMove(event->position().toPoint());
    update();
}

void PaintField::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        ED.OnLBup(event->position().toPoint());
        update();
    }
}