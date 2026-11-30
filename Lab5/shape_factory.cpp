#include "shape_factory.h"
#include "shape.h"
#include <QMap>
#include <QString>
#include <QtAlgorithms>

static QMap<QString, Shape*> &Registry() {
  static QMap<QString, Shape*> map;
  return map;
}

void ShapeFactory::Register(Shape *prototype) {
  if (prototype == nullptr) {
    return;
  }

  QString key = prototype->TypeName();

  if (Registry().contains(key)) {
    delete Registry().value(key);
  }

  Registry().insert(key, prototype);
}

Shape *ShapeFactory::Create(const QString &typeName) {
  Shape *proto = Registry().value(typeName, nullptr);
  return proto ? proto->Clone() : nullptr;
}

void ShapeFactory::Clear() {
  qDeleteAll(Registry());
  Registry().clear();
}