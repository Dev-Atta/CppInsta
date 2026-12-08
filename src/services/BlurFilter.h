#pragma once
#include "services/Filter.h"

class BlurFilter : public Filter {
public:
    void apply(Image& image) const override;
};
