#include "shape_file.h"
#include "shape.h"
#include <QFile>
#include <QTextStream>
#include <QCoreApplication>
#include <QDir>
#include <QDebug>
#include "shape_factory.h"
#include <QStringList>

static QString FilePath() {
  return QDir(QCoreApplication::applicationDirPath()).filePath("shapes.txt");
}

void ShapeFile::Clear() {
  QFile f(FilePath());

  if(!f.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text)) {
    qWarning() << "не вдалося відкрити " << FilePath();
  }
}

void ShapeFile::Append(const Shape *shape) {
  QFile f(FilePath());

  if(!f.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
    qWarning() << "не вдалося відкрити " << FilePath();
    return;
  }

  QTextStream out(&f);
  out << shape->TypeName() << '\t'
      << shape->X1() << '\t'
      << shape->Y1() << '\t'
      << shape->X2() << '\t'
      << shape->Y2() << '\n';
}

QList<Shape*> ShapeFile::Load(const QString &path) {
  QList<Shape*> result;

  QFile f(path);
  if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) {
    qWarning() << "не вдалося відкрити" << path;
    return result;
  }

  QTextStream in(&f);
  while (!in.atEnd()) {
    QString line = in.readLine().trimmed();
    if (line.isEmpty()) {
      continue;
    }

    QStringList parts = line.split('\t');
    if (parts.size() != 5) {
      qWarning() << "погана строка:" << line;
      continue;
    }

    bool ok1, ok2, ok3, ok4;
    int x1 = parts[1].toInt(&ok1);
    int y1 = parts[2].toInt(&ok2);
    int x2 = parts[3].toInt(&ok3);
    int y2 = parts[4].toInt(&ok4);
    if (!(ok1 && ok2 && ok3 && ok4)) {
      qWarning() << "погані координати:" << line;
      continue;
    }

    Shape *s = ShapeFactory::Create(parts[0]);
    if (s == nullptr) {
      qWarning() << "невідомий тип" << parts[0];
      continue;
    }

    s->Set(x1, y1, x2, y2);
    result.append(s);
  }

  return result;
}