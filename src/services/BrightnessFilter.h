#pragma once
#include "services/Filter.h"

class BrightnessFilter : public Filter {
public:
    void apply(Image& image) const override;
};
