#include "Point.h"
// Реализация методов в классе point
#include <windows.h>
extern HDC hdc;

// Конструктор, используем конструктор предка, но добавляем обработку нового
// поля
Point::Point(int _x, int _y) : Location(_x, _y) {}

// Деструктор
Point::~Point() {}

bool Point::IsVisible() { return Visible; }
void Point::SetVisible(bool newVisible) { Visible = newVisible; }

// Переместить обьект
void Point::MoveTo(int newX, int newY) {
  Hide();     // Скрыли старую точку
  SetX(newX); // Изменили координату Х
  SetY(newY); // Изменили координату У
  Show();     // Показали новую точку
}