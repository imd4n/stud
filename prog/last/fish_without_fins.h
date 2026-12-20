#ifndef FISH_WITHOUT_FINS_H
#define FISH_WITHOUT_FINS_H

#include "fish_with_dif_tail.h" // Ќаследуемс€ от рыбки с ласточкиным хвостом

class FishWithoutFins : public FishWithDifTail
{
    public:
        FishWithoutFins(int InitX, int InitY, int InitLength = 140, int InitHeight = 70);

        // ѕереопредел€ем отрисовку плавников (делаем пустой, чтобы их не было)
        void DrawFins(COLORREF body, COLORREF outline) override;

        void Show() override;
        void Hide() override;
};

#endif // FISH_WITHOUT_FINS_H
