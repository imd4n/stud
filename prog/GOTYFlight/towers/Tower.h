#ifndef TOWER_H
#define TOWER_H

#include "Obstacle.h"

// Дом-препятствие: рисуется от основания (x, y) вверх.
class Tower : public Obstacle {
public:
  Tower(int _x = 0, int _y = 0);
  virtual ~Tower();

  virtual void show() override;
  virtual void hide() override;

  int getID() override { return TOWER_ID; }
};

// Упрощённый дом: только контур, без этажей и окон.
class SmallTower : public Tower {
public:
  SmallTower(int _x = 0, int _y = 0);
  virtual ~SmallTower() = default;

  void show() override;
  void hide() override;
  int getID() override { return SMALL_TOWER_ID; }
};

#endif
