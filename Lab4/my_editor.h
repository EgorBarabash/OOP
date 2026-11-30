#ifndef MYEDITOR_H
#define MYEDITOR_H

#include <QPoint>

class Shape;      // forward declaration
class QPainter;

class MyEditor {
  private:
    static constexpr int MAX_SHAPES = 102;
    Shape **pshape = nullptr;
    int count = 0;
    Shape* current = nullptr;
    QPoint start;
    bool dragging = false;

  public:
    MyEditor() = default;
    ~MyEditor();

    MyEditor(const MyEditor &) = delete;
    MyEditor &operator=(const MyEditor &) = delete;

    void Start(Shape *shape);
    void OnLBdown(QPoint pos);
    void OnMouseMove(QPoint pos);
    void OnLBup(QPoint pos);
    void OnPaint(QPainter &painter) const;
};

#endif // MYEDITOR_H