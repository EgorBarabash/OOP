#include "shape_objects_editor.h"
#include "editor.h"
#include "shape.h"

ShapeObjectsEditor::~ShapeObjectsEditor() {
    for (int i = 0; i < shapeCount; ++i) {
        delete pcshape[i];
    }
    delete editor;
}

void ShapeObjectsEditor::StartPointEditor() {
    delete editor;
    editor = new PointEditor();
}

void ShapeObjectsEditor::StartLineEditor() {
    delete editor;
    editor = new LineEditor();
}

void ShapeObjectsEditor::StartRectEditor() {
    delete editor;
    editor = new RectEditor();
}

void ShapeObjectsEditor::StartEllipseEditor() {
    delete editor;
    editor = new EllipseEditor();
}

void ShapeObjectsEditor::onLBdown(QPoint pos) {
    if (editor) {
        editor->onLBdown(pos);
    }
}

void ShapeObjectsEditor::onMouseMove(QPoint pos) {
    if (editor) {
        editor->onMouseMove(pos);
    }
}

void ShapeObjectsEditor::onLBup(QPoint pos) {
   if(editor == nullptr) {
        return;
    }
    Shape *shape = editor->onLBup(pos);
    if(shape == nullptr) {
        return;
    }

    if(shapeCount >= MAX_SHAPES) {
        delete shape;
        return;
    }
    pcshape[shapeCount++] = shape;

}

void ShapeObjectsEditor::onPaint(QPainter &painter) const {
    for (int i = 0; i < shapeCount; ++i) {
        pcshape[i]->Show(painter);
    }
    if (editor) {
        editor->onPaint(painter);
    }
}