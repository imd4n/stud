#include "fish.h"

Fish::Fish(int InitX, int InitY, int InitLength, int InitHeight)
    : Point(InitX, InitY), bodyLength(InitLength), bodyHeight(InitHeight) {}

void Fish::DrawBody(COLORREF body, COLORREF outline)
{
    int cx = GetX();
    int cy = GetY();
    int hw = bodyLength / 2;
    int hh = bodyHeight / 2;

    HPEN hPen = CreatePen(PS_SOLID, 2, outline);
    HBRUSH hBrush = CreateSolidBrush(body);
    HGDIOBJ oldPen = SelectObject(hdc, hPen);
    HGDIOBJ oldBrush = SelectObject(hdc, hBrush);

    Ellipse(hdc, cx - hw, cy - hh, cx + hw, cy + hh);

    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(hBrush);
    DeleteObject(hPen);
}

void Fish::DrawTail(COLORREF body, COLORREF outline)
{
    int cx = GetX();
    int cy = GetY();
    int hw = bodyLength / 2;
    int hh = bodyHeight / 2;

    HPEN hPen = CreatePen(PS_SOLID, 2, outline);
    HBRUSH hBrush = CreateSolidBrush(body);
    HGDIOBJ oldPen = SelectObject(hdc, hPen);
    HGDIOBJ oldBrush = SelectObject(hdc, hBrush);

    POINT tail[4] = {
        { cx - hw + 2,  cy - hh / 3 },
        { cx - hw - hh, cy - hh },
        { cx - hw - hh, cy + hh },
        { cx - hw + 2,  cy + hh / 3 }
    };
    Polygon(hdc, tail, 4);

    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(hBrush);
    DeleteObject(hPen);
}

void Fish::DrawFins(COLORREF body, COLORREF outline)
{
    int cx = GetX();
    int cy = GetY();
    int hw = bodyLength / 2;
    int hh = bodyHeight / 2;

    HPEN hPen = CreatePen(PS_SOLID, 2, outline);
    HBRUSH hBrush = CreateSolidBrush(body);
    HGDIOBJ oldPen = SelectObject(hdc, hPen);
    HGDIOBJ oldBrush = SelectObject(hdc, hBrush);

    POINT finTop[3] = {
        { cx - hw / 3, cy - hh + 2 },
        { cx + hw / 8, cy - hh - hh / 2 },
        { cx + hw / 3, cy - hh + 2 }
    };
    Polygon(hdc, finTop, 3);

    POINT finBot[3] = {
        { cx - hw / 3, cy + hh - 2 },
        { cx + hw / 8, cy + hh + hh / 3 },
        { cx + hw / 3, cy + hh - 2 }
    };
    Polygon(hdc, finBot, 3);

    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(hBrush);
    DeleteObject(hPen);
}

void Fish::DrawStripes(COLORREF color)
{
    int cx = GetX();
    int cy = GetY();
    int hw = bodyLength / 2;
    int hh = bodyHeight / 2;

    HPEN stripPen = CreatePen(PS_SOLID, 2, color);
    HGDIOBJ oldStrip = SelectObject(hdc, stripPen);

    int stripX[2] = { cx - hw / 3, cx };
    for (int i = 0; i < 2; ++i)
    {
        MoveToEx(hdc, stripX[i], cy - hh + 4, nullptr);
        LineTo(hdc, stripX[i] - 6, cy + hh - 4);
    }

    SelectObject(hdc, oldStrip);
    DeleteObject(stripPen);
}

void Fish::DrawEye()
{
    int cx = GetX();
    int cy = GetY();
    int hw = bodyLength / 2;
    int hh = bodyHeight / 2;

    int ex = cx + hw / 2;
    int ey = cy - hh / 4;
    int r = hh / 5;

    HBRUSH white = CreateSolidBrush(RGB(255, 255, 255));
    HBRUSH black = CreateSolidBrush(RGB(0, 0, 0));
    HPEN ePen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
    HGDIOBJ op = SelectObject(hdc, ePen);
    HGDIOBJ ob = SelectObject(hdc, white);

    Ellipse(hdc, ex - r, ey - r, ex + r, ey + r);

    SelectObject(hdc, black);
    int pr = (r > 3) ? (r / 2) : 2;
    Ellipse(hdc, ex - pr, ey - pr, ex + pr, ey + pr);

    SelectObject(hdc, ob);
    SelectObject(hdc, op);
    DeleteObject(white);
    DeleteObject(black);
    DeleteObject(ePen);
}

void Fish::Grow(int amount)
{
    bodyLength += amount;
    bodyHeight += amount / 2;
}

void Fish::Show()
{
    Visible = true;
    DrawBody(RGB(255, 150, 30), RGB(140, 60, 0));
    DrawTail(RGB(255, 150, 30), RGB(140, 60, 0));
    DrawFins(RGB(255, 150, 30), RGB(140, 60, 0));
    DrawStripes(RGB(200, 90, 0));
    DrawEye();
}

void Fish::Hide()
{
    if (!Visible) return;
    Visible = false;
    DrawBody(RGB(20, 90, 140), RGB(20, 90, 140));
    DrawTail(RGB(20, 90, 140), RGB(20, 90, 140));
    DrawFins(RGB(20, 90, 140), RGB(20, 90, 140));
}
