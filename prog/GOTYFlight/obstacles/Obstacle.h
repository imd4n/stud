#ifndef OBSTACLE_H
#define OBSTACLE_H

#include "Point.h"

// Ветвь препятствий: объекты, которые приближаются к самолёту справа.
// Башни и ракета опасны, звёздочка из той же ветви даёт бессмертие.
// Класс остаётся абстрактным: show()/hide()/getID() реализуют потомки.
class Obstacle : public Point {
public:
  // Единые идентификаторы типов ветви (для коллизий в main).
  static constexpr int TOWER_ID = 0;
  static constexpr int MAGIC_TOWER_ID = 1;
  static constexpr int SMALL_TOWER_ID = 2;
  static constexpr int CRYSTAL_TOWER_ID = 3;
  static constexpr int ROCKET_ID = 4;
  static constexpr int STAR_ID = 5;

private:
  int width = 0;      // ширина хитбокса
  int height = 0;     // высота хитбокса
  int collisionX = 0; // начало хитбокса относительно точки отрисовки
  int collisionY = 0;

protected:
  void setWidth(int newWidth);
  void setHeight(int newHeight);
  void setCollisionX(int newX);
  void setCollisionY(int newY);

public:
  Obstacle(int _x, int _y);
  virtual ~Obstacle();

  // Общее для ветви движение справа налево на заданной скорости.
  void moveLeft(int speed);

  virtual int getID() = 0;

  int getWidth();
  int getHeight();
  int getCollisionX();
  int getCollisionY();
};

#endif
