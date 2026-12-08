#pragma once
#include "ui/screens/Screen.h"
#include "ui/widgets/Label.h"
#include "ui/widgets/TextBox.h"
#include "ui/widgets/Button.h"

// change the display name and the bio of the signed in account
class EditProfileScreen : public Screen {
private:
    Label nameLabel;
    Label bioLabel;
    Label errorLabel;
    TextBox nameBox;
    TextBox bioBox;
    Button saveButton;
public:
    EditProfileScreen(AppContext* context);
    void update() override;
    void draw() const override;
};
