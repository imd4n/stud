#ifndef FISH_WITH_DIF_TAIL_H
#define FISH_WITH_DIF_TAIL_H

#include "fish.h"

class FishWithDifTail : public Fish
{
public:
    FishWithDifTail(int InitX, int InitY, int InitLength = 140, int InitHeight = 70);

    void DrawTail(COLORREF body, COLORREF outline) override;
    void Show() override;
    void Hide() override;
};

#endif // FISH_WITH_DIF_TAIL_H
