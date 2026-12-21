#ifndef OBSTACLE_H
#define OBSTACLE_H

#include "Point.h"

// Ветвь препятствий: объекты, которые приближаются к самолёту справа.
// Башни и ракета опасны, звёздочка из той же ветви даёт бессмертие.
// Класс остаётся абстрактным: Show()/Hide()/GetID() реализуют потомки.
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
  void SetWidth(int newWidth);
  void SetHeight(int newHeight);
  void SetCollisionX(int newX);
  void SetCollisionY(int newY);

public:
  Obstacle(int _x, int _y);
  ~Obstacle() override;

  // Общее для ветви движение справа налево на заданной скорости.
  void MoveLeft(int speed);

  virtual int GetID() = 0;

  int GetWidth();
  int GetHeight();
  int GetCollisionX();
  int GetCollisionY();
};

#endif
