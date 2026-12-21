#include "beautifulfish.h"

BeautifulFish::BeautifulFish(int InitX, int InitY, int InitLength, int InitHeight)
    : Fish(InitX, InitY, InitLength, InitHeight) {}

void BeautifulFish::Show()
{
    Visible = true;
    DrawBody(RGB(230, 30, 30), RGB(255, 215, 0));
    DrawTail(RGB(230, 30, 30), RGB(255, 215, 0));
    DrawFins(RGB(230, 30, 30), RGB(255, 215, 0));
    DrawStripes(RGB(255, 255, 0));
    DrawEye();
}

void BeautifulFish::Hide()
{
    if (!Visible) return;
    Visible = false;
    DrawBody(RGB(20, 90, 140), RGB(20, 90, 140));
    DrawTail(RGB(20, 90, 140), RGB(20, 90, 140));
    DrawFins(RGB(20, 90, 140), RGB(20, 90, 140));
}
