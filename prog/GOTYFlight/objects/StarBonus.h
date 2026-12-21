#ifndef STARBONUS_H
#define STARBONUS_H

#include "Obstacle.h"

// Класс звёздочки (бонус)
class StarBonus : public Obstacle {
public:
  StarBonus(int x, int y) : Obstacle(x, y) {
    setWidth(30);
    setHeight(30);
  }
  ~StarBonus() override = default;

  void show() override;
  void hide() override;

  int getID() override { return STAR_ID; }
};

#endif
