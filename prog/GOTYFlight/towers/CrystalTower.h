#ifndef CRYSTALTOWER_H
#define CRYSTALTOWER_H

#include "MagicTower.h"

// Вертикальное продолжение магической башни: выше и ярче кристалл.
class CrystalTower : public MagicTower {
public:
  CrystalTower(int _x = 0, int _y = 0);
  virtual ~CrystalTower();

  void show() override;
  void hide() override;
  int getID() override { return CRYSTAL_TOWER_ID; }
};

#endif
