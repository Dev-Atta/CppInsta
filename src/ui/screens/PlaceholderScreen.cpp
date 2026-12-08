#include "ui/screens/PlaceholderScreen.h"

PlaceholderScreen::PlaceholderScreen(AppContext* context, const std::string& screenTitle, const std::string& text) : Screen(context, false),
    title(screenTitle),
    message(text, 18, LABEL_MUTED) {
    message.setCentered(true);
}

void PlaceholderScreen::update() {
    message.setBounds(colX + 16, colHeight / 2 - 40, colWidth - 32, 18);
}

void PlaceholderScreen::draw() const {
    drawBackground();
    drawTopBar(title);
    message.draw();
}
