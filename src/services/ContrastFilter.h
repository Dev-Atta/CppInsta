#pragma once
#include "services/Filter.h"

class ContrastFilter : public Filter {
public:
    void apply(Image& image) const override;
};
