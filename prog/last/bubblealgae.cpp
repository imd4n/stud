#include "bubblealgae.h"

BubbleAlgae::BubbleAlgae(int InitX, int InitY, int InitHeight, int InitBlades)
    : RegularAlgae(InitX, InitY, InitHeight, InitBlades)
{
}

void BubbleAlgae::DrawBlade(int lx, int ly, int dir, int len, COLORREF color)
{
    (void)len;

    COLORREF berryColor = color;
    if (color == RGB(0, 170, 60))
        berryColor = RGB(0, 220, 180);

    HBRUSH hBrush = CreateSolidBrush(berryColor);
    HPEN   hPen   = CreatePen(PS_SOLID, 1, berryColor);
    HGDIOBJ oldBrush = SelectObject(hdc, hBrush);
    HGDIOBJ oldPen   = SelectObject(hdc, hPen);

    int r = 8;
    int cx = lx + dir * (r + 2);
    int cy = ly - 4;

    Ellipse(hdc, cx - r, cy - r, cx + r, cy + r);

    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
    DeleteObject(hPen);
    DeleteObject(hBrush);
}

void BubbleAlgae::Show()
{
    Visible = true;
    DrawStem(RGB(0, 170, 60));
}

void BubbleAlgae::Hide()
{
    if (!Visible) return;
    Visible = false;
    DrawStem(RGB(20, 90, 140));
}
