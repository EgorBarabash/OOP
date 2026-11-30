#include "my_editor.h"
#include "shape.h"

MyEditor &MyEditor::Instance() {
  static MyEditor instance;
  return instance;
}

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

const Shape* MyEditor::OnLBup(QPoint pos) {
  if(dragging != true) {
    return nullptr;
  }
  dragging = false;
  current->SetRubber(false);
  current->SetByDrag(start, pos);

   const Shape *added = Add(current);
  if (added != nullptr) {
    current = current->Clone();
  }
  return added;
}

void MyEditor::OnPaint(QPainter &painter) const {
  for (int i = 0; i < count; i++) {
    pshape[i]->Show(painter); 
  }
  if (dragging && current != nullptr) {
    current->Show(painter);
  }
}

void MyEditor::Select(int index) {
  for (int i = 0; i < count; i++) {
    pshape[i]->SetSelected(false);
  }
  if(0 <= index && index < count) {
    pshape[index]->SetSelected(true);
  }
}

bool MyEditor::Remove(int index) {
 if(index < 0 || index >= count) {
  return false;
 }

 delete pshape[index];

 for(int i = index; i < count - 1;i++) {
  pshape[i] = pshape[i+1];
 }
   count--;
 pshape[count] = nullptr;


 return true;
}

const Shape *MyEditor::Add(Shape *shape) {
  if (shape == nullptr) {
    return nullptr;
  }

  if (pshape == nullptr) {
    pshape = new Shape*[MAX_SHAPES];
  }

  if (count >= MAX_SHAPES) {
    return nullptr;
  }

  pshape[count] = shape;
  count++;
  return shape;
}

MyEditor::~MyEditor() {
  for(int i = 0;i < count; i++) {
    delete pshape[i];
  }
  delete[] pshape;
  delete current;
}