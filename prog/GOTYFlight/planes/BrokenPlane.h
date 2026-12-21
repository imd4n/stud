#ifndef BROKENPLANE_H
#define BROKENPLANE_H

#include "Plane.h"

// Сломанный самолёт: показывается после столкновения.
class BrokenPlane : public Plane {
public:
  void Fuselage(bool f) override;
  void Wings(bool f) override;
  void Hvost(bool f) override;

  BrokenPlane(int _x = 0, int _y = 0);
  ~BrokenPlane() override;
};

#endif
