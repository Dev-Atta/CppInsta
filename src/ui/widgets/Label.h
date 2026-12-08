#pragma once
#include <string>
#include "ui/widgets/Widget.h"

enum LabelStyle {
    LABEL_NORMAL,
    LABEL_MUTED,
    LABEL_ERROR,
    LABEL_SUCCESS
};

class Label : public Widget {
private:
    std::string text;
    float size;
    LabelStyle style;
    bool centered;
public:
    Label(const std::string& labelText, float labelSize, LabelStyle labelStyle);
    void setText(const std::string& newText);
    void setStyle(LabelStyle newStyle);
    void setCentered(bool value);
    void draw() const override;
};
