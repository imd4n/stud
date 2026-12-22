#include "Obstacle.h"

Obstacle::Obstacle(int _x, int _y) : Point(_x, _y) {}

Obstacle::~Obstacle() {}

void Obstacle::MoveLeft(int speed) { MoveTo(GetX() - speed, GetY()); }

void Obstacle::SetWidth(int newWidth) { width = newWidth; }
void Obstacle::SetHeight(int newHeight) { height = newHeight; }
void Obstacle::SetCollisionX(int newX) { collisionX = newX; }
void Obstacle::SetCollisionY(int newY) { collisionY = newY; }

int Obstacle::GetHeight() { return height; }
int Obstacle::GetWidth() { return width; }
int Obstacle::GetCollisionX() { return x + collisionX; }
int Obstacle::GetCollisionY() { return y + collisionY; }
