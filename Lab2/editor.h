#ifndef EDITOR_H
#define EDITOR_H

#include <QPainter>
#include <QPen>
#include <QPoint>

class Shape;

class Editor {

  public:
    virtual ~Editor() {};

    virtual void onLBdown(QPoint pos) = 0;
    virtual Shape *onLBup(QPoint pos) = 0;
    virtual void onMouseMove(QPoint pos) = 0;
    virtual void onPaint(QPainter &painter) const = 0;

};

class ShapeEditor : public Editor {
 
  protected: 
    QPoint start;
    QPoint current;
    bool dragging = false;

    static QPen RubberPen();

  public:
    void onLBdown(QPoint pos) override;
    void onMouseMove(QPoint pos) override; 
};

class PointEditor : public ShapeEditor {

  public: 
    Shape *onLBup(QPoint pos) override;
    void onPaint(QPainter &painter) const override;

};

class LineEditor : public ShapeEditor {

  public: 
    Shape *onLBup(QPoint pos) override;
    void onPaint(QPainter &painter) const override;

};

class RectEditor : public ShapeEditor {

  public: 
    Shape *onLBup(QPoint pos) override;
    void onPaint(QPainter &painter) const override;

};


class EllipseEditor : public ShapeEditor {

  public: 
    Shape *onLBup(QPoint pos) override;
    void onPaint(QPainter &painter) const override;

};


#endif // EDITOR_H
