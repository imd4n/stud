#ifndef STARBONUS_H
#define STARBONUS_H

#include "Point.h"

// Класс звёздочки (бонус)
class StarBonus : public Point {
private:
  int width = 30;
  int height = 30;

public:
  StarBonus(int x, int y) : Point(x, y) {}
  ~StarBonus() override = default;

  void show() override;
  void hide() override;

  // Методы для коллизии
  int getCollisionX();
  int getCollisionY();
  int getWidth();
  int getHeight();
};

#endif
