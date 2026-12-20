#include "fish_with_dif_fin.h"

FishWithDifFin::FishWithDifFin(int InitX, int InitY, int InitLength, int InitHeight)
    : Fish(InitX, InitY, InitLength, InitHeight) {}

void FishWithDifFin::DrawFins(COLORREF body, COLORREF outline)
{
    int cx = GetX();
    int cy = GetY();
    int hw = bodyLength / 2;
    int hh = bodyHeight / 2;

    HPEN hPen = CreatePen(PS_SOLID, 2, outline);
    HBRUSH hBrush = CreateSolidBrush(body);
    HGDIOBJ oldPen = SelectObject(hdc, hPen);
    HGDIOBJ oldBrush = SelectObject(hdc, hBrush);

    POINT finTop[5] = {
        { cx - hw / 4, cy - hh + 2 },
        { cx - hw / 3, cy - hh - hh },
        { cx - hw,     cy - hh - hh - 10 },
        { cx - hw / 2, cy - hh - 10 },
        { cx + hw / 4, cy - hh + 2 }
    };
    Polygon(hdc, finTop, 5);

    POINT finBot[5] = {
        { cx - hw / 4, cy + hh - 2 },
        { cx - hw / 3, cy + hh + hh },
        { cx - hw,     cy + hh + hh + 10 },
        { cx - hw / 2, cy + hh + 10 },
        { cx + hw / 4, cy + hh - 2 }
    };
    Polygon(hdc, finBot, 5);

    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(hBrush);
    DeleteObject(hPen);
}

void FishWithDifFin::Show()
{
    Visible = true;
    DrawBody(RGB(255, 150, 30), RGB(140, 60, 0));
    DrawTail(RGB(255, 150, 30), RGB(140, 60, 0));
    DrawFins(RGB(255, 150, 30), RGB(140, 60, 0));
    DrawStripes(RGB(200, 90, 0));
    DrawEye();
}

void FishWithDifFin::Hide()
{
    if (!Visible) return;
    Visible = false;
    DrawBody(RGB(20, 90, 140), RGB(20, 90, 140));
    DrawTail(RGB(20, 90, 140), RGB(20, 90, 140));
    DrawFins(RGB(20, 90, 140), RGB(20, 90, 140));
}
