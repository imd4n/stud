#ifndef BUBBLEALGAE_H
#define BUBBLEALGAE_H

#include "regularalgae.h"

class BubbleAlgae : public RegularAlgae
{
    protected:
        void DrawBlade(int lx, int ly, int dir, int len, COLORREF color) override;

    public:
        BubbleAlgae(int InitX, int InitY, int InitHeight = 240, int InitBlades = 6);

        void Show() override;
        void Hide() override;
};

#endif // BUBBLEALGAE_H
