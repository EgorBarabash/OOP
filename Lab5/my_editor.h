#ifndef MYEDITOR_H
#define MYEDITOR_H

#include <QPoint>

class Shape;      // forward declaration
class QPainter;

class MyEditor {
  private:
    MyEditor() = default;

    static constexpr int MAX_SHAPES = 102;
    Shape **pshape = nullptr;
    int count = 0;
    Shape* current = nullptr;
    QPoint start;
    bool dragging = false;

  public:
    static MyEditor &Instance();
    ~MyEditor();

    MyEditor(const MyEditor &) = delete;
    MyEditor &operator=(const MyEditor &) = delete;

    void Start(Shape *shape);
    void OnLBdown(QPoint pos);
    void OnMouseMove(QPoint pos);
    const Shape* OnLBup(QPoint pos);
    void OnPaint(QPainter &painter) const;

    void Select(int index);
    bool Remove(int index);
    const Shape *Add(Shape *shape);
};

#endif // MYEDITOR_H