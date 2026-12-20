#ifndef FISH_WITH_DIF_FIN_H
#define FISH_WITH_DIF_FIN_H

#include "fish.h"

class FishWithDifFin : public Fish
{
public:
    FishWithDifFin(int InitX, int InitY, int InitLength = 140, int InitHeight = 70);

    void DrawFins(COLORREF body, COLORREF outline) override;
    void Show() override;
    void Hide() override;
};

#endif // FISH_WITH_DIF_FIN_H
