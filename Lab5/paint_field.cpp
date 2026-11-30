#include "paint_field.h"
#include <QPainter>
#include <QMouseEvent>
#include "my_editor.h"
#include "shape.h"

void PaintField::Start(Shape *shape) {
     MyEditor::Instance().Start(shape);
}

void PaintField::Select(int index) {
     MyEditor::Instance().Select(index);
     update();
}

bool PaintField::Remove(int index) {
     bool result = MyEditor::Instance().Remove(index);
     update();

     return result;
}

void PaintField::AddShapes(const QList<Shape*> &shapes) {
  for (Shape *s : shapes) {
    const Shape *added = MyEditor::Instance().Add(s);
    if (added != nullptr) {
      emit shapeAdded(added);
    } else {
      delete s;
    }
  }
  update();
}

PaintField::PaintField(QWidget *parent) : QWidget(parent) {
}

void PaintField::paintEvent(QPaintEvent *) {

    QPainter painter(this);
    painter.fillRect(rect(), QColor(255,255,255));
     MyEditor::Instance().OnPaint(painter);

}

void PaintField::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
         MyEditor::Instance().OnLBdown(event->position().toPoint());
        update();
    }
}

void PaintField::mouseMoveEvent(QMouseEvent *event) {
     MyEditor::Instance().OnMouseMove(event->position().toPoint());
    update();
}

void PaintField::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        const Shape *added = MyEditor::Instance().OnLBup(event->position().toPoint());

        if(added != nullptr) {
            emit shapeAdded(added);
        }

        update();
    }
}