#ifndef IFISH_H
#define IFISH_H

#include <windows.h>

class IFish
{
public:
    virtual ~IFish() = default;

    virtual void DrawBody(COLORREF body, COLORREF outline) = 0;
    virtual void DrawTail(COLORREF body, COLORREF outline) = 0;
    virtual void DrawFins(COLORREF body, COLORREF outline) = 0;
    virtual void DrawStripes(COLORREF color) = 0;
    virtual void DrawEye() = 0;
};

#endif // IFISH_H
