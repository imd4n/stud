#include "Rockets.h"
#include <windows.h>

extern HDC hdc;

Rockets::Rockets(int _x, int _y) : Obstacle(_x, _y) {
  SetCollisionX(0);
  SetCollisionY(0);
  SetWidth(10);
  SetHeight(20);
}

void Rockets::Show() {
  HBRUSH brush = CreateSolidBrush(RGB(255, 255, 255));
  RECT rect = {x, y, x + GetWidth(), y + GetHeight()};
  FillRect(hdc, &rect, brush);
  DeleteObject(brush);
}

void Rockets::Hide() {
  HBRUSH brush = CreateSolidBrush(RGB(0, 0, 0));
  RECT rect = {x, y, x + GetWidth(), y + GetHeight()};
  FillRect(hdc, &rect, brush);
  DeleteObject(brush);
}

