#include "ui/widgets/Toast.h"
#include "core/DrawHelper.h"
#include "core/Theme.h"
#include "raylib.h"

const double Toast::SHOW_SECONDS = 2.0;

Toast::Toast() {
    shownAt = 0;
    visible = false;
}

void Toast::show(const std::string& message) {
    text = message;
    shownAt = GetTime();
    visible = true;
}

void Toast::draw() const {
    if (!visible) {
        return;
    }
    double age = GetTime() - shownAt;
    if (age > SHOW_SECONDS) {
        return;
    }
    //the last half second fades out
    float alpha = 1;
    if (age > SHOW_SECONDS - 0.5) {
        alpha = (float)((SHOW_SECONDS - age) / 0.5);
    }
    float width = measureLabel(text, 16) + 40;
    Rectangle area = {(GetScreenWidth() - width) / 2, (float)GetScreenHeight() - 130, width, 40};
    DrawRectangleRounded(area, 0.5f, 8, Fade(Theme::get().text(), alpha));
    drawLabel(text, area.x + 20, area.y + 11, 16, Fade(Theme::get().card(), alpha));
}
