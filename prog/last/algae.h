#ifndef ALGAE_H
#define ALGAE_H

#include <windows.h>
#include "point.h"

// Абстрактный базовый класс для водорослей
class AbstractAlgae : public Point
{
protected:
    int height;
    int phase;
    int blades;

    virtual void DrawStem(COLORREF color) = 0;
    virtual void DrawBlade(int lx, int ly, int dir, int len, COLORREF color) = 0;

public:
    AbstractAlgae(int InitX, int InitY, int InitHeight = 260, int InitBlades = 6);
    ~AbstractAlgae() override = default;

    int GetHeight() const;
    virtual void Next();
};

#endif // ALGAE_H
