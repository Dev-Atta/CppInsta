#include "services/Filter.h"

Filter::Filter() {strength = 50;}

Filter::~Filter() {
}

Filter& Filter::setStrength(int value) {
    if (value < 0) {
        value = 0;
    }
    if (value > 100) {
        value = 100;
    }
    strength = value;
    return *this;
}

int Filter::getStrength() const {
    return strength;
}
