#ifndef REGULARALGAE_H
#define REGULARALGAE_H

#include "algae.h"

class RegularAlgae : public AbstractAlgae
{
protected:
    void DrawStem(COLORREF color) override;
    void DrawBlade(int lx, int ly, int dir, int len, COLORREF color) override;

public:
    RegularAlgae(int InitX, int InitY, int InitHeight = 260, int InitBlades = 6);

    void Show() override;
    void Hide() override;
};

#endif // REGULARALGAE_H
