#ifndef MAGICTOWER_H
#define MAGICTOWER_H

#include "Tower.h"

// Высокая фиолетовая башня с магическим кристаллом вместо шпиля.
class MagicTower : public Tower {
public:
  MagicTower(int _x = 0, int _y = 0);
  virtual ~MagicTower();

  void show() override;
  void hide() override;
  int getID() override { return MAGIC_TOWER_ID; }
};

#endif
