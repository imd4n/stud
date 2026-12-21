#include "fish_with_dif_tail.h"

FishWithDifTail::FishWithDifTail(int InitX, int InitY, int InitLength, int InitHeight)
    : Fish(InitX, InitY, InitLength, InitHeight) {}

void FishWithDifTail::DrawTail(COLORREF body, COLORREF outline)
{
    int cx = GetX();
    int cy = GetY();
    int hw = bodyLength / 2;
    int hh = bodyHeight / 2;

    HPEN hPen = CreatePen(PS_SOLID, 2, outline);
    HBRUSH hBrush = CreateSolidBrush(body);
    HGDIOBJ oldPen = SelectObject(hdc, hPen);
    HGDIOBJ oldBrush = SelectObject(hdc, hBrush);

    POINT tail[5] = {
        { cx - hw + 2,      cy - hh / 3 },
        { cx - hw - hh - 5, cy - hh - 5 },
        { cx - hw - hh / 2, cy },
        { cx - hw - hh - 5, cy + hh + 5 },
        { cx - hw + 2,      cy + hh / 3 }
    };
    Polygon(hdc, tail, 5);

    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(hBrush);
    DeleteObject(hPen);
}

void FishWithDifTail::Show()
{
    Visible = true;
    DrawBody(RGB(255, 150, 30), RGB(140, 60, 0));
    DrawTail(RGB(255, 150, 30), RGB(140, 60, 0));
    DrawFins(RGB(255, 150, 30), RGB(140, 60, 0));
    DrawStripes(RGB(200, 90, 0));
    DrawEye();
}

void FishWithDifTail::Hide()
{
    if (!Visible) return;
    Visible = false;
    DrawBody(RGB(20, 90, 140), RGB(20, 90, 140));
    DrawTail(RGB(20, 90, 140), RGB(20, 90, 140));
    DrawFins(RGB(20, 90, 140), RGB(20, 90, 140));
}
