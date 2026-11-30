#ifndef SHAPE_H
#define SHAPE_H

#include <QPainter>
#include <QRect>
#include <QPen>
#include <QBrush>
#include <QPoint>

class Shape {
  protected:
    int xs1 = 0;
    int ys1 = 0;
    int xs2 = 0;
    int ys2 = 0;

  protected:
    QRect Bounds() const;

    QPen pen = QPen(Qt::black);
    QBrush brush = QBrush(Qt::NoBrush);
    bool rubber = false;

    void ApplyStyle(QPainter &painter) const;
public:
    virtual ~Shape() {}
    void Set(int x1, int y1, int x2, int y2);
    virtual void Show(QPainter &painter) = 0;
    void SetRubber(bool on);
    virtual void SetByDrag(QPoint start, QPoint cur);
    virtual Shape* Clone() const = 0;
};


#endif // SHAPE_H
