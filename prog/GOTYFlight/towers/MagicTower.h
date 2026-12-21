#ifndef MAGICTOWER_H
#define MAGICTOWER_H

#include "Tower.h"

// Высокая фиолетовая башня с магическим кристаллом вместо шпиля.
class MagicTower : public Tower {
public:
  MagicTower(int _x = 0, int _y = 0);
  ~MagicTower() override;

  void Show() override;
  void Hide() override;
  int GetID() override { return MAGIC_TOWER_ID; }
};

#endif
