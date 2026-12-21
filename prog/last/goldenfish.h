#ifndef GOLDENFISH_H
#define GOLDENFISH_H

#include "beautifulfish.h"

class GoldenFish : public BeautifulFish
{
public:
    GoldenFish(int InitX, int InitY, int InitLength = 140, int InitHeight = 70);

    void Show() override;
    void Hide() override;
};

#endif // GOLDENFISH_H
