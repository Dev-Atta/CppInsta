#pragma once
#include <string>
#include "ui/widgets/Widget.h"

//a row with a text on the left and an on/off switch on the right
class Toggle : public Widget {
private:
    std::string text;
    bool on;
    bool changed;
public:
    Toggle(const std::string& label, bool startOn);
    bool isOn() const;
    void setOn(bool value);
    bool wasChanged() const;
    void update() override;
    void draw() const override;
};
