#ifndef PLANE_H
#define PLANE_H

#include "IPlane.h"
#include "Point.h"

// Базовый самолёт: задаёт спрайт и хитбокс.
class Plane : public Point, public IPlane {
private:
  int width;      // ширина хитбокса
  int height;     // высота хитбокса
  int collisionX; // начало хитбокса относительно точки отрисовки
  int collisionY;

protected:
  void SetWidth(int newWidth);
  void SetHeight(int newHeight);
  void SetCollisionX(int newX);
  void SetCollisionY(int newY);

public:
  void Fuselage(bool f) override;
  void Wings(bool f) override;
  void Hvost(bool f) override;

  Plane(int _x = 0, int _y = 0);
  ~Plane() override;

  void Show() override;
  void Hide() override;

  int GetWidth();
  int GetHeight();
  int GetCollisionX();
  int GetCollisionY();
};

#endif
