#include "point.h"

HDC hdc = nullptr;

Point::Point(int InitX, int InitY) : Location(InitX, InitY), Visible(false) {}

bool Point::IsVisible() const { return Visible; }
void Point::SetVisible(bool NewVisible) { Visible = NewVisible; }

void Point::Show() { Visible = true; }
void Point::Hide() { Visible = false; }

void Point::MoveTo(int NewX, int NewY)
{
    bool wasVisible = IsVisible();
    if (wasVisible) Hide();
    SetX(NewX);
    SetY(NewY);
    if (wasVisible) Show();
}
