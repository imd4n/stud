#include "goldenfish.h"

GoldenFish::GoldenFish(int InitX, int InitY, int InitLength, int InitHeight)
    : BeautifulFish(InitX, InitY, InitLength, InitHeight) {}

void GoldenFish::Show()
{
    Visible = true;
    DrawBody(RGB(255, 215, 0), RGB(139, 69, 19));
    DrawTail(RGB(255, 215, 0), RGB(139, 69, 19));
    DrawFins(RGB(255, 215, 0), RGB(139, 69, 19));
    DrawStripes(RGB(255, 255, 255));
    DrawEye();
}

void GoldenFish::Hide()
{
    if (!Visible) return;
    Visible = false;
    DrawBody(RGB(20, 90, 140), RGB(20, 90, 140));
    DrawTail(RGB(20, 90, 140), RGB(20, 90, 140));
    DrawFins(RGB(20, 90, 140), RGB(20, 90, 140));
}
