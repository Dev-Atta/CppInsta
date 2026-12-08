#include "ui/screens/LoginScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/MainScreen.h"
#include "ui/screens/SignUpScreen.h"
#include "services/UserManager.h"
#include "core/Session.h"

LoginScreen::LoginScreen(AppContext* context, bool adding) : Screen(context, adding),
    title("FASTgram", 40, LABEL_NORMAL),
    subtitle("Share moments from campus", 16, LABEL_MUTED),
    errorLabel("", 15, LABEL_ERROR),
    username("Username", 20, false),
    password("Password", 40, true),
    loginButton("Log in", true),
    signUpButton("Create an account", false) {
    addingAccount = adding;
    username.setFocused(true);
}

void LoginScreen::layout() {
    float x = colX + 24;
    float width = colWidth - 48;
    float y = colHeight / 2 - 200;
    if (y < 40) {
        y = 40;
    }
    title.setBounds(x, y, width, 40);
    title.setCentered(true);
    subtitle.setBounds(x, y + 52, width, 16);
    subtitle.setCentered(true);
    username.setBounds(x, y + 110, width, 48);
    password.setBounds(x, y + 170, width, 48);
    errorLabel.setBounds(x, y + 230, width, 15);
    loginButton.setBounds(x, y + 262, width, 48);
    signUpButton.setBounds(x, y + 322, width, 48);
}

void LoginScreen::tryLogin() {
    Account* account = ctx->users->login(username.getText(), password.getText());
    if (account == nullptr) {
        errorLabel.setText(ctx->users->getLastError());
        return;
    }
    if (!ctx->session->logIn(account)) {
        errorLabel.setText("Three accounts are already signed in");
        return;
    }
    ctx->screens->replaceAll(new MainScreen(ctx));
}

void LoginScreen::update() {
    layout();
    username.update();
    password.update();
    loginButton.update();
    signUpButton.update();
    if (loginButton.wasClicked() || IsKeyPressed(KEY_ENTER)) {
        tryLogin();
    }
    if (signUpButton.wasClicked()) {
        ctx->screens->push(new SignUpScreen(ctx));
    }
}

void LoginScreen::draw() const {
    drawBackground();
    title.draw();
    subtitle.draw();
    username.draw();
    password.draw();
    errorLabel.draw();
    loginButton.draw();
    signUpButton.draw();
    // the back arrow only shows when another account is being added
    if (addingAccount) {
        drawTopBar("Add account");
    }
}
