#ifndef ROCKETS_H
#define ROCKETS_H

#include "Obstacle.h"

// Вражеская ракета: небольшой прямоугольник, летит справа налево.
class Rockets : public Obstacle {
public:
  Rockets(int _x, int _y);
  ~Rockets() override = default;

  void Show() override;
  void Hide() override;

  int GetID() override { return ROCKET_ID; }
};

#endif
