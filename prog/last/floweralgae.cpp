#include "floweralgae.h"
#include <cmath>

FlowerAlgae::FlowerAlgae(int InitX, int InitY, int InitHeight, int InitBlades)
    : AbstractAlgae(InitX, InitY, InitHeight, InitBlades) {}

void FlowerAlgae::DrawBlade(int lx, int ly, int dir, int len, COLORREF color)
{
    HBRUSH hBrush = CreateSolidBrush(color);
    HGDIOBJ oldBrush = SelectObject(hdc, hBrush);

    POINT leaf[3] = {
        { lx, ly },
        { lx + dir * len, ly - 8 },
        { lx + dir * 6,   ly - 18 }
    };
    Polygon(hdc, leaf, 3);

    SelectObject(hdc, oldBrush);
    DeleteObject(hBrush);
}

void FlowerAlgae::DrawStem(COLORREF color)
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

    // Отрисовка цветка на вершине
    COLORREF petal = color;
    if (color == RGB(0, 170, 60))       petal = RGB(80, 220, 120);
    else if (color == RGB(20, 90, 140)) petal = RGB(20, 90, 140);

    HBRUSH hBrush = CreateSolidBrush(petal);
    HGDIOBJ oldBrush = SelectObject(hdc, hBrush);
    HPEN fPen = CreatePen(PS_SOLID, 1, petal);
    HGDIOBJ oldFPen = SelectObject(hdc, fPen);

    const int R = 7;
    const int D = 10;
    for (int k = 0; k < 5; ++k)
    {
        double ang = k * 2.0 * 3.14159265 / 5.0 + phase * 0.05;
        int px = topX + (int)(D * cos(ang));
        int py = topY + (int)(D * sin(ang));
        Ellipse(hdc, px - R, py - R, px + R, py + R);
    }

    SelectObject(hdc, oldFPen);
    SelectObject(hdc, oldBrush);
    DeleteObject(fPen);
    DeleteObject(hBrush);
}

void FlowerAlgae::Show()
{
    Visible = true;
    DrawStem(RGB(0, 170, 60));
}

void FlowerAlgae::Hide()
{
    if (!Visible) return;
    Visible = false;
    DrawStem(RGB(20, 90, 140));
}
