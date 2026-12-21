#include "Plane.h"
#include <windows.h>

extern HDC hdc;

void Plane::Fuselage(bool f) {
  HPEN pen = CreatePen(PS_SOLID, 2,
                       f ? RGB(255, 255, 255) : RGB(0, 0, 0));
  SelectObject(hdc, pen);

  MoveToEx(hdc, x, y, NULL);
  LineTo(hdc, x + 10, y + 10);

  MoveToEx(hdc, x, y, NULL);
  LineTo(hdc, x - 10, y + 10);

  MoveToEx(hdc, x + 10, y + 10, NULL);
  LineTo(hdc, x + 10, y + 50);

  MoveToEx(hdc, x - 10, y + 10, NULL);
  LineTo(hdc, x - 10, y + 50);

  MoveToEx(hdc, x + 10, y + 75, NULL);
  LineTo(hdc, x + 10, y + 95);

  MoveToEx(hdc, x - 10, y + 75, NULL);
  LineTo(hdc, x - 10, y + 95);

  DeleteObject(pen);
}

void Plane::Wings(bool f) {
  HPEN pen = CreatePen(PS_SOLID, 2,
                       f ? RGB(255, 255, 255) : RGB(0, 0, 0));
  SelectObject(hdc, pen);

  MoveToEx(hdc, x + 10, y + 50, NULL);
  LineTo(hdc, x + 45, y + 65);

  MoveToEx(hdc, x - 10, y + 50, NULL);
  LineTo(hdc, x - 45, y + 65);

  MoveToEx(hdc, x + 45, y + 65, NULL);
  LineTo(hdc, x + 45, y + 75);

  MoveToEx(hdc, x - 45, y + 65, NULL);
  LineTo(hdc, x - 45, y + 75);

  MoveToEx(hdc, x + 45, y + 75, NULL);
  LineTo(hdc, x + 10, y + 75);

  MoveToEx(hdc, x - 45, y + 75, NULL);
  LineTo(hdc, x - 10, y + 75);

  DeleteObject(pen);
}

void Plane::Hvost(bool f) {
  HPEN pen = CreatePen(PS_SOLID, 2,
                       f ? RGB(255, 255, 255) : RGB(0, 0, 0));
  SelectObject(hdc, pen);

  MoveToEx(hdc, x + 10, y + 95, NULL);
  LineTo(hdc, x + 20, y + 100);

  MoveToEx(hdc, x - 10, y + 95, NULL);
  LineTo(hdc, x - 20, y + 100);

  MoveToEx(hdc, x + 20, y + 100, NULL);
  LineTo(hdc, x + 20, y + 103);

  MoveToEx(hdc, x - 20, y + 100, NULL);
  LineTo(hdc, x - 20, y + 103);

  MoveToEx(hdc, x + 20, y + 103, NULL);
  LineTo(hdc, x - 20, y + 103);

  DeleteObject(pen);
}

Plane::Plane(int _x, int _y) : Point(_x, _y) {
  SetWidth(90);
  SetHeight(103);
  SetCollisionX(-45);
  SetCollisionY(0);
}

Plane::~Plane() {}

void Plane::SetWidth(int newWidth) { width = newWidth; }

void Plane::SetHeight(int newHeight) { height = newHeight; }

void Plane::SetCollisionX(int newX) { collisionX = newX; }

void Plane::SetCollisionY(int newY) { collisionY = newY; }

int Plane::GetHeight() { return height; }

int Plane::GetWidth() { return width; }

int Plane::GetCollisionX() { return x + collisionX; }

int Plane::GetCollisionY() { return y + collisionY; }

void Plane::Show() {
  SetVisible(true);
  Fuselage(true);
  Wings(true);
  Hvost(true);
}

// Кадр каждый раз собирается из фона (двойная буферизация), поэтому
// Hide только снимает флаг видимости неактивного скина.
void Plane::Hide() { SetVisible(false); }
