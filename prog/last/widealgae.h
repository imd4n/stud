#ifndef WIDEALGAE_H
#define WIDEALGAE_H

#include "algae.h"

class WideAlgae : public AbstractAlgae
{
protected:
    void DrawStem(COLORREF color) override;
    void DrawBlade(int lx, int ly, int dir, int len, COLORREF color) override;

public:
    WideAlgae(int InitX, int InitY, int InitHeight = 260, int InitBlades = 5);

    void Show() override;
    void Hide() override;
};

#endif // WIDEALGAE_H
