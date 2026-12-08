#include "ui/widgets/Slider.h"
#include "core/Theme.h"

Slider::Slider() : Widget(0, 0, 0, 24) {
    value = 50;
    dragging = false;
    changed = false;
}

int Slider::getValue() const {return value;}

bool Slider::wasChanged() const {return changed;}

void Slider::update() {
    Widget::update();
    changed = false;
    if (hovered) {
        SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
    }
    if (hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {dragging = true;}
    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {dragging = false;}
    if (!dragging) {
        return;
    }
    //how far along the bar the mouse is from 0 to 1
    float fraction = (GetMousePosition().x - bounds.x) / bounds.width;
    if (fraction < 0) {
        fraction = 0;
    }
    if (fraction > 1) {
        fraction = 1;
    }
    int newValue = (int)(fraction * 100);
    if (newValue != value) {
        value = newValue;
        changed = true;
    }
}

void Slider::draw() const {
    float barY = bounds.y + bounds.height / 2 - 2;
    DrawRectangleRounded(Rectangle{bounds.x, barY, bounds.width, 4}, 1, 4, Theme::get().border());
    float knobX = bounds.x + bounds.width * value / 100;
    Color knobColor = Theme::get().accent();
    if (hovered || dragging) {
        knobColor = Theme::get().accentHover();
    }
    DrawCircleV(Vector2{knobX, bounds.y + bounds.height / 2}, 9, knobColor);
}
