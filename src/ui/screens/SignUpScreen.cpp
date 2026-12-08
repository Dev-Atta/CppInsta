#include "ui/screens/SignUpScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/MainScreen.h"
#include "services/UserManager.h"
#include "core/Session.h"

SignUpScreen::SignUpScreen(AppContext* context) : Screen(context, true),
    typeLabel("I am a", 15, LABEL_MUTED),
    extraLabel("", 15, LABEL_MUTED),
    errorLabel("", 15, LABEL_ERROR),
    studentButton("Student", true),
    facultyButton("Faculty", false),
    societyButton("Society", false),
    username("Username (lowercase)", 20, false),
    displayName("Your name", 30, false),
    password("Password (6+ characters)", 40, true),
    extra("", 40, false),
    createButton("Create account", true) {
    chooseType(1);
}

// changes which button is selected and what the last box asks for
void SignUpScreen::chooseType(int tag) {
    typeTag = tag;
    studentButton.setPrimary(tag == 1);
    facultyButton.setPrimary(tag == 2);
    societyButton.setPrimary(tag == 3);
    extra.clear();
    if (tag == 1) {
        extraLabel.setText("Roll number");
        extra.setPlaceholder("24i-0001");
    } else if (tag == 2) {
        extraLabel.setText("Department");
        extra.setPlaceholder("Computer Science");
    } else {
        extraLabel.setText("About your society");
        extra.setPlaceholder("Debating Society");
    }
}

void SignUpScreen::layout() {
    float x = colX + 24;
    float width = colWidth - 48;
    float y = Screen::TOP_BAR_HEIGHT + 20;
    float buttonWidth = (width - 20) / 3;
    typeLabel.setBounds(x, y, width, 15);
    studentButton.setBounds(x, y + 24, buttonWidth, 42);
    facultyButton.setBounds(x + buttonWidth + 10, y + 24, buttonWidth, 42);
    societyButton.setBounds(x + 2 * (buttonWidth + 10), y + 24, buttonWidth, 42);
    username.setBounds(x, y + 90, width, 48);
    displayName.setBounds(x, y + 150, width, 48);
    password.setBounds(x, y + 210, width, 48);
    extraLabel.setBounds(x, y + 276, width, 15);
    extra.setBounds(x, y + 298, width, 48);
    errorLabel.setBounds(x, y + 360, width, 15);
    createButton.setBounds(x, y + 392, width, 48);
}

void SignUpScreen::tryCreate() {
    Account* account = ctx->users->signUp(typeTag, username.getText(), displayName.getText(), password.getText(), extra.getText());
    if (account == nullptr) {
        errorLabel.setText(ctx->users->getLastError());
        return;
    }
    if (!ctx->users->save()) {
        errorLabel.setText("Could not save the account");
        return;
    }
    ctx->session->logIn(account);
    ctx->screens->replaceAll(new MainScreen(ctx));
}

void SignUpScreen::update() {
    layout();
    studentButton.update();
    facultyButton.update();
    societyButton.update();
    username.update();
    displayName.update();
    password.update();
    extra.update();
    createButton.update();
    if (studentButton.wasClicked()) {
        chooseType(1);
    }
    if (facultyButton.wasClicked()) {
        chooseType(2);
    }
    if (societyButton.wasClicked()) {
        chooseType(3);
    }
    if (createButton.wasClicked() || IsKeyPressed(KEY_ENTER)) {
        tryCreate();
    }
}

void SignUpScreen::draw() const {
    drawBackground();
    drawTopBar("Create account");
    typeLabel.draw();
    studentButton.draw();
    facultyButton.draw();
    societyButton.draw();
    username.draw();
    displayName.draw();
    password.draw();
    extraLabel.draw();
    extra.draw();
    errorLabel.draw();
    createButton.draw();
}
