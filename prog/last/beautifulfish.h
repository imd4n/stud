#ifndef BEAUTIFULFISH_H
#define BEAUTIFULFISH_H

#include "fish.h"

class BeautifulFish : public Fish
{
public:
    BeautifulFish(int InitX, int InitY, int InitLength = 140, int InitHeight = 70);

    void Show() override;
    void Hide() override;
};

#endif // BEAUTIFULFISH_H
