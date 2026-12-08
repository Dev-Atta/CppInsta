#include "ui/widgets/Button.h"
#include "core/DrawHelper.h"
#include "core/Theme.h"

Button::Button(const std::string& buttonText, bool isPrimary) : Widget(0, 0, 0, 0) {
    text = buttonText;
    primary = isPrimary;
    clicked = false;
}

void Button::setText(const std::string& newText) {text = newText;}

void Button::setPrimary(bool value) {primary = value;}

bool Button::wasClicked() const {return clicked;}

void Button::update() {
    Widget::update();
    if (hovered) {
        SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
    }
    clicked = hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

void Button::draw() const {
    Color fill = Theme::get().card();
    Color textColor = Theme::get().text();
    if (primary) {
        fill = Theme::get().accent();
        textColor = Theme::get().onAccent();
        if (hovered) {
            fill = Theme::get().accentHover();
        }
    } else if (hovered) {
        fill = Theme::get().subtleBackground();
    }
    DrawRectangleRounded(bounds, 0.35f, 8, fill);
    if (!primary) {
        DrawRectangleRoundedLinesEx(bounds, 0.35f, 8, 1.5f, Theme::get().border());
    }
    float size = 15;
    float x = bounds.x + (bounds.width - measureLabel(text, size)) / 2;
    float y = bounds.y + (bounds.height - size) / 2;
    drawLabel(text, x, y, size, textColor);
}
