#ifndef SHAPE_FILE_H
#define SHAPE_FILE_H

#include <QList>
#include <QString>

class Shape;

namespace ShapeFile {
  void Clear();
  void Append(const Shape *shape);

   QList<Shape*> Load(const QString &path);
}

#endif // SHAPE_FILE_H
