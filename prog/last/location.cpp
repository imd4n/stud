#include "location.h"

Location::Location(int InitX, int InitY) : x(InitX), y(InitY) {}

int Location::GetX() const { return x; }
void Location::SetX(int NewX) { x = NewX; }
int Location::GetY() const { return y; }
void Location::SetY(int NewY) { y = NewY; }
