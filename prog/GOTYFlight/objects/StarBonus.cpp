#include "StarBonus.h"

#include <windows.h>

extern HDC hdc;

void StarBonus::show() {
  HPEN pen = CreatePen(PS_SOLID, 2, RGB(255, 255, 0));
  HBRUSH brush = CreateSolidBrush(RGB(255, 255, 0));
  SelectObject(hdc, pen);
  SelectObject(hdc, brush);
  POINT pts[4] = {{x, y - 15}, {x + 15, y}, {x, y + 15}, {x - 15, y}};
  Polygon(hdc, pts, 4);
  DeleteObject(pen);
  DeleteObject(brush);
}

void StarBonus::hide() {
  HPEN pen = CreatePen(PS_SOLID, 2, RGB(0, 0, 0));
  HBRUSH brush = CreateSolidBrush(RGB(0, 0, 0));
  SelectObject(hdc, pen);
  SelectObject(hdc, brush);
  POINT pts[4] = {{x, y - 15}, {x + 15, y}, {x, y + 15}, {x - 15, y}};
  Polygon(hdc, pts, 4);
  DeleteObject(pen);
  DeleteObject(brush);
}

int StarBonus::getCollisionX() { return x; }
int StarBonus::getCollisionY() { return y; }
int StarBonus::getWidth() { return width; }
int StarBonus::getHeight() { return height; }
