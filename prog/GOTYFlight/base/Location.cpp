#include "Location.h"

// Конструктор
Location::Location(int _x, int _y) {
  x = _x;
  y = _y;
}

// Деструктор
Location::~Location() {}

// Геттеры
int Location::GetX() { return x; }
int Location::GetY() { return y; }

// Сеттеры
void Location::SetX(int newX) { x = newX; }
void Location::SetY(int newY) { y = newY; }