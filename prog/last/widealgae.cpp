#include "widealgae.h"
#include <cmath>

WideAlgae::WideAlgae(int InitX, int InitY, int InitHeight, int InitBlades)
    : AbstractAlgae(InitX, InitY, InitHeight, InitBlades) {}

void WideAlgae::DrawBlade(int lx, int ly, int dir, int len, COLORREF color)
{
    HBRUSH hBrush = CreateSolidBrush(color);
    HGDIOBJ oldBrush = SelectObject(hdc, hBrush);

    int L = len + 15;
    POINT leaf[4] = {
        { lx,                 ly },
        { lx + dir * (L / 2), ly - 18 },
        { lx + dir * L,       ly - 4 },
        { lx + dir * (L / 2), ly + 6 }
    };
    Polygon(hdc, leaf, 4);

    SelectObject(hdc, oldBrush);
    DeleteObject(hBrush);
}

void WideAlgae::DrawStem(COLORREF color)
{
    HPEN hPen = CreatePen(PS_SOLID, 4, color);
    HGDIOBJ oldPen = SelectObject(hdc, hPen);

    int x = GetX();
    int y = GetY();

    int sway = (int)(22 * sin(phase * 0.15));
    int topX = x + sway;
    int topY = y - height;

    int prevX = x, prevY = y;
    for (int i = 1; i <= 3; ++i)
    {
        int px = x + (topX - x) * i / 3;
        int py = y + (topY - y) * i / 3;
        px += (int)(3 * sin(phase * 0.2 + i));

        MoveToEx(hdc, prevX, prevY, nullptr);
        LineTo(hdc, px, py);
        prevX = px;
        prevY = py;
    }

    for (int i = 1; i <= blades; ++i)
    {
        int t = i * height / (blades + 1);
        int lx = x + (topX - x) * t / height;
        int ly = y - t;
        int dir = (i % 2 == 0) ? +1 : -1;
        DrawBlade(lx, ly, dir, 22, color);
    }

    SelectObject(hdc, oldPen);
    DeleteObject(hPen);
}

void WideAlgae::Show()
{
    Visible = true;
    DrawStem(RGB(0, 170, 60));
}

void WideAlgae::Hide()
{
    if (!Visible) return;
    Visible = false;
    DrawStem(RGB(20, 90, 140));
}
