#include "services/GrayscaleFilter.h"

void GrayscaleFilter::apply(Image& image) const {ImageColorGrayscale(&image);}
