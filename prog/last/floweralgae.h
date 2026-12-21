#ifndef FLOWERALGAE_H
#define FLOWERALGAE_H

#include "algae.h"

class FlowerAlgae : public AbstractAlgae
{
protected:
    void DrawStem(COLORREF color) override;
    void DrawBlade(int lx, int ly, int dir, int len, COLORREF color) override;

public:
    FlowerAlgae(int InitX, int InitY, int InitHeight = 260, int InitBlades = 4);

    void Show() override;
    void Hide() override;
};

#endif // FLOWERALGAE_H
