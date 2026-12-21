#include "Rockets.h"
#include <windows.h>

extern HDC hdc;

Rockets::Rockets(int _x, int _y) : Obstacle(_x, _y) {
  setCollisionX(0);
  setCollisionY(0);
  setWidth(10);
  setHeight(20);
}

void Rockets::show() {
  HBRUSH brush = CreateSolidBrush(RGB(255, 255, 255));
  RECT rect = {x, y, x + getWidth(), y + getHeight()};
  FillRect(hdc, &rect, brush);
  DeleteObject(brush);
}

void Rockets::hide() {
  HBRUSH brush = CreateSolidBrush(RGB(0, 0, 0));
  RECT rect = {x, y, x + getWidth(), y + getHeight()};
  FillRect(hdc, &rect, brush);
  DeleteObject(brush);
}

