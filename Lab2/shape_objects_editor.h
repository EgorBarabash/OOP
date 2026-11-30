#ifndef SHAPE_OBJECTS_EDITOR_H
#define SHAPE_OBJECTS_EDITOR_H

#include <QPoint>

class Shape;
class Editor;
class QPainter;

class ShapeObjectsEditor {

  private:
    static constexpr int MAX_SHAPES = 101;
    Shape *pcshape[MAX_SHAPES] = {};
    int shapeCount = 0;
    Editor *editor = nullptr;

  public:
    ShapeObjectsEditor() = default; 
    ~ShapeObjectsEditor();

    ShapeObjectsEditor(const ShapeObjectsEditor &) = delete;
    ShapeObjectsEditor &operator=(const ShapeObjectsEditor &) = delete;

    void StartPointEditor();
    void StartLineEditor();
    void StartRectEditor();
    void StartEllipseEditor();

    void onLBdown(QPoint pos);
    void onLBup(QPoint pos);
    void onMouseMove(QPoint pos);
    void onPaint(QPainter &painter) const;

};


#endif // SHAPE_OBJECTS_EDITOR_H
