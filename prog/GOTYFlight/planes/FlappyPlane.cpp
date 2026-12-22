#include "FlappyPlane.h"

#include <cmath>

#include "../gameSettings.h"

FlappyPlane::FlappyPlane(int InitX, int InitY)
    : Plane(InitX, InitY), startX(InitX), preciseY(InitY), velocityY(0.0) {}

void FlappyPlane::Flap() {
  if (crashed)
    return;
  velocityY = FLAP_IMPULSE;
}

// S: остановить текущий подъём, дальше снова действует гравитация.
void FlappyPlane::CancelJump() {
  if (!crashed && velocityY < 0.0)
    velocityY = 0.0;
}

// A/D: направление -1/+1; центр корпуса не уходит дальше чем на
// ширину корпуса (GetWidth()) от стартовой позиции.
void FlappyPlane::MoveSideways(int direction) {
  if (crashed || direction == 0)
    return;
  const int maxOffset = GetWidth();
  int newX = GetX() + direction * SIDE_SPEED;
  if (newX < startX - maxOffset)
    newX = startX - maxOffset;
  else if (newX > startX + maxOffset)
    newX = startX + maxOffset;
  MoveTo(newX, GetY());
}

void FlappyPlane::Update(int groundY, bool invincible) {
  if (crashed)
    return;

  velocityY += GRAVITY;
  if (velocityY > MAX_FALL_SPEED)
    velocityY = MAX_FALL_SPEED;

  preciseY += velocityY;
  int newY = static_cast<int>(std::floor(preciseY + 0.5));

  // Потолок: выше поля не улетаем.
  if (newY < playAreaTop) {
    newY = playAreaTop;
    preciseY = newY;
    velocityY = 0.0;
  }

  // Касание земли — конец залёта. Самолёт повёрнут, поэтому его
  // экранная «высота» — это половина высоты спрайта плюс половина ширины.
  const int halfOnScreen = GetHeight() / 2 + GetWidth() / 2 - 5;
  if (newY + halfOnScreen >= groundY) {
    newY = groundY - halfOnScreen;
    MoveTo(GetX(), newY);
    preciseY = newY;
    // В режиме бессмертия можно даже приземлиться и взлететь снова.
    if (!invincible) {
      crashed = true;
    } else {
      velocityY = 0.0;
    }
    return;
  }

  MoveTo(GetX(), newY);
}

void FlappyPlane::Crash() { crashed = true; }

bool FlappyPlane::IsCrashed() const { return crashed; }
