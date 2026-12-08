#pragma once
#include "ui/screens/Screen.h"
#include "ui/widgets/Label.h"
#include "ui/widgets/TextBox.h"
#include "ui/widgets/Button.h"

class LoginScreen : public Screen {
private:
    Label title;
    Label subtitle;
    Label errorLabel;
    TextBox username;
    TextBox password;
    Button loginButton;
    Button signUpButton;
    void layout();
    void tryLogin();
    bool addingAccount;
public:
    // adding is true when a second or third account is added from Settings, then there is a back arrow
    LoginScreen(AppContext* context, bool adding = false);
    void update() override;
    void draw() const override;
};
