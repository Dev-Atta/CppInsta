#include "ui/widgets/Modal.h"
#include "core/DrawHelper.h"
#include "core/Theme.h"

Modal::Modal() : yesButton("Yes", true), noButton("No", false) {
    open = false;
    askId = 0;
    answeredId = 0;
    yes = false;
}

void Modal::ask(int id, const std::string& question) {
    open = true;
    askId = id;
    text = question;
}

bool Modal::isOpen() const {return open;}

bool Modal::takeYes(int id) {
    if (yes && answeredId == id) {
        yes = false;
        return true;
    }
    return false;
}

Rectangle Modal::getCard() const {
    float width = 340;
    if (GetScreenWidth() - 40 < width) {width = GetScreenWidth() - 40;}
    float height = 150 + measureWrapped(text, width - 40, 17);
    return Rectangle{(GetScreenWidth() - width) / 2, (GetScreenHeight() - height) / 2, width, height};
}

void Modal::update() {
    if (!open) {
        return;
    }
    Rectangle card = getCard();
    float buttonY = card.y + card.height - 64;
    yesButton.setBounds(card.x + 20, buttonY, (card.width - 50) / 2, 44);
    noButton.setBounds(card.x + 30 + (card.width - 50) / 2, buttonY, (card.width - 50) / 2, 44);
    yesButton.update();
    noButton.update();
    if (yesButton.wasClicked()) {
        yes = true;
        answeredId = askId;
        open = false;
    }
    if (noButton.wasClicked() || IsKeyPressed(KEY_ESCAPE)) {
        yes = false;
        open = false;
    }
}

void Modal::draw() const {
    if (!open) {
        return;
    }
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.55f));
    Rectangle card = getCard();
    DrawRectangleRounded(card, 0.08f, 8, Theme::get().card());
    drawWrapped(text, card.x + 20, card.y + 24, card.width - 40, 17, Theme::get().text());
    yesButton.draw();
    noButton.draw();
}
