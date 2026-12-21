#ifndef LOCATION_H
#define LOCATION_H

class Location
{
private:
    int x;
    int y;

public:
    Location(int InitX, int InitY);
    virtual ~Location() = default;

    int GetX() const;
    void SetX(int NewX);
    int GetY() const;
    void SetY(int NewY);
};

#endif // LOCATION_H
