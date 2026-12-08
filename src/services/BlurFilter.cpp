#include "services/BlurFilter.h"

void BlurFilter::apply(Image& image) const {
    if (strength > 0) {
        ImageBlurGaussian(&image, strength / 10 + 1);
    }
}
