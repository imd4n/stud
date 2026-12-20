#include "fish_without_fins.h"

FishWithoutFins::FishWithoutFins(int InitX, int InitY, int InitLength, int InitHeight)
    : FishWithDifTail(InitX, InitY, InitLength, InitHeight)
{
}

void FishWithoutFins::DrawFins(COLORREF body, COLORREF outline)
{
    // Подавляем предупреждения компилятора о неиспользуемых параметрах
    (void)body;
    (void)outline;
}

void FishWithoutFins::Show()
{
    Visible = true;
    DrawBody(RGB(255, 150, 30), RGB(140, 60, 0));
    DrawTail(RGB(255, 150, 30), RGB(140, 60, 0)); // Унаследованный хвост-ласточка
    DrawFins(RGB(255, 150, 30), RGB(140, 60, 0)); // Вызовется пустой метод
    DrawStripes(RGB(200, 90, 0));
    DrawEye();
}

void FishWithoutFins::Hide()
{
    if (!Visible) return;
    Visible = false;
    DrawBody(RGB(20, 90, 140), RGB(20, 90, 140));
    DrawTail(RGB(20, 90, 140), RGB(20, 90, 140));
    DrawFins(RGB(20, 90, 140), RGB(20, 90, 140)); // Вызовется пустой метод
}
