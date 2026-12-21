#ifndef FLAPPYPLANE_H
#define FLAPPYPLANE_H

#include "Plane.h"

// Самолёт игрока: спрайт и хитбокс остаются в Plane, здесь добавляется
// только физика полёта и управление WASD.
class FlappyPlane : public Plane {
private:
  int startX;      // стартовый центр корпуса: боковой сдвиг ограничен им
  double preciseY; // дробная координата для плавной гравитации
  double velocityY;
  bool crashed = false;

public:
  FlappyPlane(int InitX, int InitY);

  void Flap();
  void CancelJump();
  void MoveSideways(int direction);
  void Update(int groundY, bool invincible);
  void Crash();
  bool IsCrashed() const;
};

#endif
