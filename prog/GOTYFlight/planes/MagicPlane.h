#ifndef MAGICPLANE_H
#define MAGICPLANE_H

#include "Plane.h"

// Магический самолёт на время бонуса: та же геометрия, другая картинка.
class MagicPlane : public Plane {
public:
  void Fuselage(bool f) override;
  void Wings(bool f) override;
  void Hvost(bool f) override;

  MagicPlane(int _x = 0, int _y = 0);
  ~MagicPlane() override;
};

#endif
