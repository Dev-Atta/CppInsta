#include "services/BrightnessFilter.h"

void BrightnessFilter::apply(Image& image) const {ImageColorBrightness(&image, (strength - 50) * 2);}
