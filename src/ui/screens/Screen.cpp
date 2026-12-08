#include "ui/screens/Screen.h"
#include "ui/screens/ScreenManager.h"
#include "core/DrawHelper.h"
#include "core/Theme.h"

Screen::Screen(AppContext* context, bool showBack) {
    ctx = context;
    hasBack = showBack;
    colX = 0;
    colWidth = 480;
    colHeight = 820;
    bottomInset = 0;
}

Screen::~Screen() {
}

void Screen::setBottomInset(float inset) {
    bottomInset = inset;
}

// the app stays in a centred column that is at most 480 wide
void Screen::updateColumn() {
    float screenWidth = GetScreenWidth();
    colWidth = 480;
    if (screenWidth < colWidth) {
        colWidth = screenWidth;
    }
    colX = (screenWidth - colWidth) / 2;
    colHeight = GetScreenHeight();
}

// the back arrow works the same on every screen that has one
void Screen::handleBack() {
    if (!hasBack) {
        return;
    }
    Rectangle area = {colX, 0, 56, TOP_BAR_HEIGHT};
    bool over = CheckCollisionPointRec(GetMousePosition(), area);
    if (over) {
        SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
    }
    if (over && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        ctx->screens->requestPop();
    }
}

void Screen::drawBackground() const {
    DrawRectangleRec(Rectangle{colX, 0, colWidth, colHeight}, Theme::get().background());
}

void Screen::drawTopBar(const std::string& title) const {
    DrawRectangleRec(Rectangle{colX, 0, colWidth, TOP_BAR_HEIGHT}, Theme::get().card());
    DrawRectangleRec(Rectangle{colX, TOP_BAR_HEIGHT - 1, colWidth, 1}, Theme::get().border());
    float textX = colX + 16;
    if (hasBack) {
        drawLabel("<", colX + 20, 10, 30, Theme::get().text());
        textX = colX + 56;
    }
    drawLabel(title, textX, 14, 22, Theme::get().text());
}
