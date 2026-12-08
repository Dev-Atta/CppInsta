#include "ui/screens/ErrorScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/LoginScreen.h"
#include "services/UserManager.h"
#include "services/PostManager.h"
#include "services/SocialGraph.h"
#include "services/NotificationManager.h"
#include "services/ChatManager.h"
#include "services/GroupManager.h"

ErrorScreen::ErrorScreen(AppContext* context) : Screen(context, false),
    heading("Your data could not be read", 22, LABEL_ERROR),
    line1("A saved file is damaged.", 16, LABEL_NORMAL),
    line2("Starting fresh keeps the old file as .bad", 16, LABEL_MUTED),
    freshButton("Start fresh", true),
    quitButton("Quit", false) {
}

void ErrorScreen::update() {
    float x = colX + 24;
    float width = colWidth - 48;
    float y = colHeight / 2 - 120;
    heading.setBounds(x, y, width, 22);
    line1.setBounds(x, y + 44, width, 16);
    line2.setBounds(x, y + 70, width, 16);
    freshButton.setBounds(x, y + 120, width, 48);
    quitButton.setBounds(x, y + 180, width, 48);
    freshButton.update();
    quitButton.update();
    if (freshButton.wasClicked()) {
        if (ctx->users->isDamaged()) {
            ctx->users->startEmpty();
        }
        if (ctx->posts->isDamaged()) {
            ctx->posts->startEmpty();
        }
        if (ctx->graph->isDamaged()) {
            ctx->graph->startEmpty();
        }
        if (ctx->notifications->isDamaged()) {
            ctx->notifications->startEmpty();
        }
        if (ctx->chats->isDamaged()) {
            ctx->chats->startEmpty();
        }
        if (ctx->groups->isDamaged()) {
            ctx->groups->startEmpty();
        }
        ctx->users->ensureAdmin();
        ctx->users->ensureBot();
        ctx->users->save();
        ctx->screens->replaceAll(new LoginScreen(ctx));
    }
    if (quitButton.wasClicked()) {
        ctx->quitRequested = true;
    }
}

void ErrorScreen::draw() const {
    drawBackground();
    heading.draw();
    line1.draw();
    line2.draw();
    freshButton.draw();
    quitButton.draw();
}
