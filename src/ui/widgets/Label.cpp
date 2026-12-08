#include "ui/widgets/Label.h"
#include "core/DrawHelper.h"
#include "core/Theme.h"

Label::Label(const std::string& labelText, float labelSize, LabelStyle labelStyle) : Widget(0, 0, 0, labelSize) {
    text = labelText;
    size = labelSize;
    style = labelStyle;
    centered = false;
}

void Label::setText(const std::string& newText) {text = newText;}

void Label::setStyle(LabelStyle newStyle) {style = newStyle;}

void Label::setCentered(bool value) {centered = value;}

void Label::draw() const {
    Color color = Theme::get().text();
    if (style == LABEL_MUTED) {
        color = Theme::get().secondaryText();
    } else if (style == LABEL_ERROR) {
        color = Theme::get().error();
    } else if (style == LABEL_SUCCESS) {
        color = Theme::get().success();
    }
    float x = bounds.x;
    if (centered) {
        x = bounds.x + (bounds.width - measureLabel(text, size)) / 2;
    }
    drawLabel(text, x, bounds.y, size, color);
}
