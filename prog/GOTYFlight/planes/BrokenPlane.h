#ifndef BROKENPLANE_H
#define BROKENPLANE_H

#include "Plane.h"

// Сломанный самолёт: показывается после столкновения.
class BrokenPlane : public Plane {
public:
  void fuselage(bool f) override;
  void wings(bool f) override;
  void hvost(bool f) override;

  BrokenPlane(int _x = 0, int _y = 0);
  virtual ~BrokenPlane();
};

#endif
