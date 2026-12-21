#include "algae.h"

AbstractAlgae::AbstractAlgae(int InitX, int InitY, int InitHeight, int InitBlades)
    : Point(InitX, InitY), height(InitHeight), phase(0), blades(InitBlades) {}

int AbstractAlgae::GetHeight() const {
    return height;
}
void AbstractAlgae::Next() {
    phase++;
}
