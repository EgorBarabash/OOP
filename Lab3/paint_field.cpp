#include "paint_field.h"
#include <QPainter>
#include <QMouseEvent>

PaintField::PaintField(QWidget *parent) : QWidget(parent) {
}

void PaintField::startPointEditor() {
    shapes.StartPointEditor();
}

void PaintField::startLineEditor() {
    shapes.StartLineEditor();
}

void PaintField::startRectEditor() {
    shapes.StartRectEditor();
}

void PaintField::startEllipseEditor() {
    shapes.StartEllipseEditor();
}

void PaintField::paintEvent(QPaintEvent *) {

    QPainter painter(this);
    painter.fillRect(rect(), QColor(255,255,255));
    shapes.onPaint(painter);

}

void PaintField::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        shapes.onLBdown(event->position().toPoint());
        update();
    }
}

void PaintField::mouseMoveEvent(QMouseEvent *event) {
    shapes.onMouseMove(event->position().toPoint());
    update();
}

void PaintField::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        shapes.onLBup(event->position().toPoint());
        update();
    }
}