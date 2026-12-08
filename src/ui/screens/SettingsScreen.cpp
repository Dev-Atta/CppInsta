#include "ui/screens/SettingsScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/EditProfileScreen.h"
#include "ui/screens/LoginScreen.h"
#include "ui/screens/MainScreen.h"
#include "services/UserManager.h"
#include "services/PostManager.h"
#include "services/SocialGraph.h"
#include "services/TextFiles.h"
#include "ui/widgets/Toast.h"
#include "ui/widgets/Modal.h"
#include "core/Session.h"
#include "core/DrawHelper.h"
#include "core/Theme.h"

SettingsScreen::SettingsScreen(AppContext* context) : Screen(context, true),
    themeToggle("Dark theme", Theme::get().isDark()),
    fullscreenToggle("Full screen (F11)", IsWindowFullscreen()),
    editButton("Edit profile", false),
    addAccountButton("Add another account", false),
    exportButton("Export my data", false),
    aboutButton("About", false),
    deleteButton("Delete my account", false),
    logoutButton("Log out", true) {
    for (int i = 0; i < 3; i++) {
        switchButtons[i] = new Button("Switch", false);
    }
}

SettingsScreen::~SettingsScreen() {
    for (int i = 0; i < 3; i++) {
        delete switchButtons[i];
    }
}

void SettingsScreen::layout() {
    float x = colX + 16;
    float width = colWidth - 32;
    float viewTop = Screen::TOP_BAR_HEIGHT;
    scroll.setBounds(colX, viewTop, colWidth, colHeight - viewTop - bottomInset);
    float y = viewTop + 12 - scroll.getOffset();
    themeToggle.setBounds(x, y, width, 48);
    fullscreenToggle.setBounds(x, y + 58, width, 48);
    editButton.setBounds(x, y + 116, width, 48);
    // one row for every signed in account
    y += 200;
    for (int i = 0; i < ctx->session->getCount(); i++) {
        switchButtons[i]->setBounds(x + width - 90, y + i * 44, 90, 36);
    }
    y += ctx->session->getCount() * 44 + 4;
    addAccountButton.setBounds(x, y, width, 48);
    exportButton.setBounds(x, y + 76, width, 48);
    aboutButton.setBounds(x, y + 134, width, 48);
    deleteButton.setBounds(x, y + 192, width, 48);
    logoutButton.setBounds(x, y + 250, width, 48);
    scroll.setContentHeight(y + 250 + 48 + 20 - Screen::TOP_BAR_HEIGHT + scroll.getOffset());
}

// after the current account is gone the next signed in account is shown or the login screen
void SettingsScreen::leaveToStart() {
    if (ctx->session->getCount() > 0) {
        ctx->screens->replaceAll(new MainScreen(ctx));
    } else {
        ctx->screens->replaceAll(new LoginScreen(ctx));
    }
}

void SettingsScreen::deleteAccount() {
    Account* me = ctx->session->getCurrent();
    int id = me->getId();
    // the session must forget the account before it is deleted
    ctx->session->logOut();
    if (ctx->users->deleteAccount(id)) {
        ctx->toast->show("Account deleted");
    }
    leaveToStart();
}

void SettingsScreen::update() {
    if (ctx->modal->takeYes(DELETE_QUESTION)) {
        deleteAccount();
        return;
    }
    layout();
    scroll.update();
    themeToggle.update();
    fullscreenToggle.update();
    editButton.update();
    addAccountButton.update();
    exportButton.update();
    aboutButton.update();
    deleteButton.update();
    logoutButton.update();
    for (int i = 0; i < ctx->session->getCount(); i++) {
        switchButtons[i]->update();
    }

    if (themeToggle.wasChanged()) {
        Theme::get().setDark(themeToggle.isOn());
        saveTheme(Theme::get().isDark());
    }
    if (fullscreenToggle.wasChanged()) {
        ToggleFullscreen();
    }
    fullscreenToggle.setOn(IsWindowFullscreen());
    if (editButton.wasClicked()) {
        ctx->screens->push(new EditProfileScreen(ctx));
        return;
    }
    for (int i = 0; i < ctx->session->getCount(); i++) {
        if (switchButtons[i]->wasClicked() && ctx->session->getAt(i) != ctx->session->getCurrent()) {
            ctx->session->switchTo(i);
            ctx->screens->replaceAll(new MainScreen(ctx));
            return;
        }
    }
    if (addAccountButton.wasClicked()) {
        if (ctx->session->isFull()) {
            ctx->toast->show("You can sign in with three accounts at most");
        } else {
            ctx->screens->push(new LoginScreen(ctx, true));
            return;
        }
    }
    Account* me = ctx->session->getCurrent();
    if (exportButton.wasClicked()) {
        bool saved = exportAccount(*me, *ctx->posts, ctx->graph->followerCount(me->getId()), ctx->graph->followingCount(me->getId()));
        if (saved) {
            ctx->toast->show("Saved data/export_" + me->getUsername() + ".txt");
        } else {
            ctx->toast->show("Could not save the export file");
        }
    }
    if (aboutButton.wasClicked()) {
        ctx->toast->show("FASTgram - OOP semester project");
    }
    if (deleteButton.wasClicked()) {
        // admin and bot accounts are built in and stay
        if (me->getTypeTag() == 4) {
            ctx->toast->show("The admin account cannot be deleted");
        } else {
            ctx->modal->ask(DELETE_QUESTION, "Delete your account? Your posts, comments, chats and follows will be removed for good.");
        }
    }
    if (logoutButton.wasClicked()) {
        ctx->session->logOut();
        leaveToStart();
    }
}

void SettingsScreen::draw() const {
    drawBackground();
    float x = colX + 16;
    float width = colWidth - 32;
    scroll.begin();
    themeToggle.draw();
    fullscreenToggle.draw();
    editButton.draw();
    float labelY = Screen::TOP_BAR_HEIGHT + 12 + 172 - scroll.getOffset();
    drawLabel("Signed in accounts", x, labelY, 16, Theme::get().secondaryText());
    float rowY = labelY + 28;
    for (int i = 0; i < ctx->session->getCount(); i++) {
        Account* person = ctx->session->getAt(i);
        std::string name = person->getDisplayName() + " (@" + person->getUsername() + ")";
        drawLabel(name, x + 4, rowY + i * 44 + 9, 16, Theme::get().text());
        if (person == ctx->session->getCurrent()) {
            drawLabel("current", x + width - 80, rowY + i * 44 + 10, 15, Theme::get().success());
        } else {
            switchButtons[i]->draw();
        }
    }
    addAccountButton.draw();
    exportButton.draw();
    aboutButton.draw();
    deleteButton.draw();
    logoutButton.draw();
    scroll.end();
    scroll.draw();
    drawTopBar("Settings");
}
