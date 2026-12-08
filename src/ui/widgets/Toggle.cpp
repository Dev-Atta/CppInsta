#include "ui/widgets/Toggle.h"
#include "core/DrawHelper.h"
#include "core/Theme.h"

Toggle::Toggle(const std::string& label, bool startOn) : Widget(0, 0, 0, 0) {
    text = label;
    on = startOn;
    changed = false;
}

bool Toggle::isOn() const {return on;}

void Toggle::setOn(bool value) {on = value;}

bool Toggle::wasChanged() const {return changed;}

void Toggle::update() {
    Widget::update();
    if (hovered) {
        SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
    }
    changed = hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    if (changed) {
        on = !on;
    }
}

void Toggle::draw() const {
    DrawRectangleRounded(bounds, 0.25f, 8, Theme::get().card());
    DrawRectangleRoundedLinesEx(bounds, 0.25f, 8, 1.5f, Theme::get().border());
    drawLabel(text, bounds.x + 14, bounds.y + (bounds.height - 17) / 2, 17, Theme::get().text());

    //the switch is a pill with a circle that sits left when off and right when on
    Rectangle pill = {bounds.x + bounds.width - 60, bounds.y + (bounds.height - 24) / 2, 46, 24};
    Color fill = Theme::get().border();
    float knobX = pill.x + 12;
    if (on) {
        fill = Theme::get().accent();
        knobX = pill.x + pill.width - 12;
    }
    DrawRectangleRounded(pill, 1, 8, fill);
    DrawCircleV(Vector2{knobX, pill.y + 12}, 9, WHITE);
}
