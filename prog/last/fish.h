#ifndef FISH_H
#define FISH_H

#include <windows.h>
#include "point.h"
#include "ifish.h"

class Fish : public Point, public IFish
{
protected:
    int bodyLength;
    int bodyHeight;

public:
    Fish(int InitX, int InitY, int InitLength = 100, int InitHeight = 50);
    ~Fish() override = default;

    int GetBodyLength() const { return bodyLength; }
    int GetBodyHeight() const { return bodyHeight; }
    virtual void Grow(int amount = 10);

    // Реализация интерфейса IFish
    void DrawBody(COLORREF body, COLORREF outline) override;
    void DrawTail(COLORREF body, COLORREF outline) override;
    void DrawFins(COLORREF body, COLORREF outline) override;
    void DrawStripes(COLORREF color) override;
    void DrawEye() override;

    void Show() override;
    void Hide() override;
};

#endif // FISH_H
