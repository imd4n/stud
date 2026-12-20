#ifndef POINT_H
#define POINT_H

#include <windows.h>
#include "location.h"

extern HDC hdc;

class Point : public Location
{
protected:
    bool Visible;

public:
    Point(int InitX, int InitY);
    ~Point() override = default;

    bool IsVisible() const;
    void SetVisible(bool NewVisible);

    virtual void Show();
    virtual void Hide();
    virtual void MoveTo(int NewX, int NewY);
};

#endif // POINT_H
