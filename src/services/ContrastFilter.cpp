#include "services/ContrastFilter.h"

void ContrastFilter::apply(Image& image) const {ImageColorContrast(&image, (strength - 50) * 2);}
