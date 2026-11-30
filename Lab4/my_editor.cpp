#include "my_editor.h"
#include "shape.h"

void MyEditor::Start(Shape *shape) {
  delete current;
  current = shape;
  dragging = false;
}

void MyEditor::OnLBdown(QPoint pos) {
  if(current == nullptr) {
    return;
  }

  start = pos;
  dragging = true;

  current->SetRubber(true);
  current->SetByDrag(pos, pos);
}

void MyEditor::OnMouseMove(QPoint pos) {
  if(dragging != true) {
    return;
  }
  current->SetByDrag(start, pos);
}

void MyEditor::OnLBup(QPoint pos) {
  if(dragging != true) {
    return;
  }
  dragging = false;
  current->SetRubber(false);
  current->SetByDrag(start, pos);

  if(pshape == nullptr) {
    pshape = new Shape*[MAX_SHAPES];
  }

  if(count < MAX_SHAPES) {
    pshape[count] = current;
    count++;
    current = current->Clone();
  }

  return;
}

void MyEditor::OnPaint(QPainter &painter) const {
  for (int i = 0; i < count; i++) {
    pshape[i]->Show(painter); 
  }
  if (dragging && current != nullptr) {
    current->Show(painter);
  }
}

MyEditor::~MyEditor() {
  for(int i = 0;i < count; i++) {
    delete pshape[i];
  }
  delete[] pshape;
  delete current;
}