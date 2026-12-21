#include "Obstacle.h"

Obstacle::Obstacle(int _x, int _y) : Point(_x, _y) {}

Obstacle::~Obstacle() {}

void Obstacle::moveLeft(int speed) { setX(getX() - speed); }

void Obstacle::setWidth(int newWidth) { width = newWidth; }
void Obstacle::setHeight(int newHeight) { height = newHeight; }
void Obstacle::setCollisionX(int newX) { collisionX = newX; }
void Obstacle::setCollisionY(int newY) { collisionY = newY; }

int Obstacle::getHeight() { return height; }
int Obstacle::getWidth() { return width; }
int Obstacle::getCollisionX() { return x + collisionX; }
int Obstacle::getCollisionY() { return y + collisionY; }
