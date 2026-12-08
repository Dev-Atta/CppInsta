#pragma once
#include "ui/screens/Screen.h"
#include "ui/widgets/Label.h"
#include "ui/widgets/TextBox.h"
#include "ui/widgets/Button.h"

class SignUpScreen : public Screen {
private:
    int typeTag;
    Label typeLabel;
    Label extraLabel;
    Label errorLabel;
    Button studentButton;
    Button facultyButton;
    Button societyButton;
    TextBox username;
    TextBox displayName;
    TextBox password;
    TextBox extra;
    Button createButton;
    void layout();
    void chooseType(int tag);
    void tryCreate();
public:
    SignUpScreen(AppContext* context);
    void update() override;
    void draw() const override;
};
