#include "ui/screens/EditProfileScreen.h"
#include "ui/screens/ScreenManager.h"
#include "services/UserManager.h"
#include "ui/widgets/Toast.h"
#include "core/Session.h"

EditProfileScreen::EditProfileScreen(AppContext* context) : Screen(context, true),
    nameLabel("Display name", 15, LABEL_MUTED),
    bioLabel("Bio (100 characters at most)", 15, LABEL_MUTED),
    errorLabel("", 15, LABEL_ERROR),
    nameBox("Name", 30, false),
    bioBox("Bio", 100, false),
    saveButton("Save", true) {
    Account* me = ctx->session->getCurrent();
    nameBox.setText(me->getDisplayName());
    bioBox.setText(me->getBio());
    nameBox.setFocused(true);
}

void EditProfileScreen::update() {
    float x = colX + 16;
    float width = colWidth - 32;
    float y = Screen::TOP_BAR_HEIGHT + 20;
    nameLabel.setBounds(x, y, width, 15);
    nameBox.setBounds(x, y + 24, width, 48);
    bioLabel.setBounds(x, y + 90, width, 15);
    bioBox.setBounds(x, y + 114, width, 48);
    errorLabel.setBounds(x, y + 176, width, 15);
    saveButton.setBounds(x, y + 204, width, 48);
    nameBox.update();
    bioBox.update();
    saveButton.update();
    if (!saveButton.wasClicked()) {
        return;
    }
    Account* me = ctx->session->getCurrent();
    if (!me->setDisplayName(nameBox.getText())) {
        errorLabel.setText("Name must be 1-30 characters and not blank");
        return;
    }
    if (!me->setBio(bioBox.getText())) {
        errorLabel.setText("Bio must be 100 characters at most");
        return;
    }
    ctx->users->save();
    ctx->toast->show("Profile saved");
    ctx->screens->requestPop();
}

void EditProfileScreen::draw() const {
    drawBackground();
    nameLabel.draw();
    nameBox.draw();
    bioLabel.draw();
    bioBox.draw();
    errorLabel.draw();
    saveButton.draw();
    drawTopBar("Edit profile");
}
