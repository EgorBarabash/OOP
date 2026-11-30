#ifndef SHAPE_FACTORY_H
#define SHAPE_FACTORY_H

class Shape;
class QString;

namespace ShapeFactory {
  void Register(Shape *prototype);

  Shape *Create(const QString &typeName);

  void Clear();
}

#endif // SHAPE_FACTORY_H
