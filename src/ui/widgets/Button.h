#pragma once
#include <string>
#include "ui/widgets/Widget.h"

class Button : public Widget {
private:
    std::string text;
    bool primary;
    bool clicked;
public:
    Button(const std::string& buttonText, bool isPrimary);
    void setText(const std::string& newText);
    void setPrimary(bool value);
    bool wasClicked() const;
    void update() override;
    void draw() const override;
};
