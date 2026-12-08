#pragma once
#include "ui/widgets/Widget.h"

class Slider : public Widget {
private:
    int value;
    bool dragging;
    bool changed;
public:
    Slider();
    int getValue() const;
    bool wasChanged() const;
    void update() override;
    void draw() const override;
};
