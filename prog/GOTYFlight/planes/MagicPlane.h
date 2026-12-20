#ifndef MAGICPLANE_H
#define MAGICPLANE_H

#include "Plane.h"

// Магический самолёт на время бонуса: та же геометрия, другая картинка.
class MagicPlane : public Plane {
public:
  void fuselage(bool f) override;
  void wings(bool f) override;
  void hvost(bool f) override;

  MagicPlane(int _x = 0, int _y = 0);
  virtual ~MagicPlane();
};

#endif
