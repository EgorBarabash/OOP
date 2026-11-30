#ifndef SHAPE_H
#define SHAPE_H

#include <QPainter>
#include <QRect>

class Shape {
  protected:
    int xs1 = 0;
    int ys1 = 0;
    int xs2 = 0;
    int ys2 = 0;

  protected:
    QRect Bounds() const;
public:
    virtual ~Shape() {}
    void Set(int x1, int y1, int x2, int y2);
    virtual void Show(QPainter &painter) const = 0;
};

class RectShape : public Shape {

  public:
    void Show(QPainter &painter) const override;
};

class EllipseShape : public Shape {

  public:
    void Show(QPainter &painter) const override;
};

class LineShape : public Shape {

  public:
    void Show(QPainter &painter) const override;
};

class PointShape : public Shape {

  public:
    void Show(QPainter &painter) const override;
};

#endif // SHAPE_H
