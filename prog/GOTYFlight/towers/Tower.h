#ifndef TOWER_H
#define TOWER_H

#include "Obstacle.h"

// Дом-препятствие: рисуется от основания (x, y) вверх.
class Tower : public Obstacle {
public:
  Tower(int _x = 0, int _y = 0);
  ~Tower() override;

  void Show() override;
  void Hide() override;

  int GetID() override { return TOWER_ID; }
};

// Упрощённый дом: только контур, без этажей и окон.
class SmallTower : public Tower {
public:
  SmallTower(int _x = 0, int _y = 0);
  ~SmallTower() override = default;

  void Show() override;
  void Hide() override;
  int GetID() override { return SMALL_TOWER_ID; }
};

#endif
