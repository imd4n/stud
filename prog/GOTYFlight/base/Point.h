#ifndef POINT_H
#define POINT_H

#include "Location.h"

// Потомок "точка"
class Point : public Location {
protected:
  bool Visible = false; // виден ли объект сейчас (активный скин самолёта)

public:
  Point(int _x, int _y);                 // Конструктор
  ~Point() override;                       // Деструктор

  bool IsVisible();
  void SetVisible(bool newVisible);

  // Функции для работы с точкой
  virtual void Show() = 0; // Показать точку
  virtual void Hide() = 0; // Скрыть точку

  void MoveTo(int newX, int newY); // Перемещение
}; // class Point

#endif