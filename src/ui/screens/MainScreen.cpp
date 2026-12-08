#include "ui/screens/MainScreen.h"
#include "ui/screens/HomeScreen.h"
#include "ui/screens/ExploreScreen.h"
#include "ui/screens/NewPostScreen.h"
#include "ui/screens/NotificationScreen.h"
#include "ui/screens/ChatListScreen.h"
#include "ui/screens/ProfileScreen.h"
#include "services/SocialGraph.h"
#include "services/NotificationManager.h"
#include "services/ActionManager.h"
#include "services/ChatManager.h"
#include "core/Session.h"
#include "core/DrawHelper.h"
#include "core/Theme.h"

const char* TAB_NAMES[6] = {"Home", "Explore", "Post", "Alerts", "Chats", "Profile"};

MainScreen::MainScreen(AppContext* context) : Screen(context, false) {
    tabs[0] = new HomeScreen(ctx);
    tabs[1] = new ExploreScreen(ctx);
    tabs[2] = new NewPostScreen(ctx);
    tabs[3] = new NotificationScreen(ctx);
    tabs[4] = new ChatListScreen(ctx);
    tabs[5] = new ProfileScreen(ctx, ctx->session->getCurrent(), false);
    current = 0;
}

MainScreen::~MainScreen() {
    for (int i = 0; i < TAB_COUNT; i++) {
        delete tabs[i];
    }
}

// where the undo message is drawn after a post was deleted
Rectangle MainScreen::getUndoArea() const {
    return Rectangle{colX + 16, colHeight - BAR_HEIGHT - 52, colWidth - 32, 40};
}

void MainScreen::update() {
    // another screen can ask to jump to a tab
    if (ctx->requestedTab >= 0) {
        current = ctx->requestedTab;
        ctx->requestedTab = -1;
    }
    // Ctrl+N opens the Post tab from anywhere in the main window
    if (IsKeyPressed(KEY_N) && (IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL))) {
        current = 2;
    }
    float barY = colHeight - BAR_HEIGHT;
    float tabWidth = colWidth / TAB_COUNT;
    for (int i = 0; i < TAB_COUNT; i++) {
        Rectangle area = {colX + i * tabWidth, barY, tabWidth, BAR_HEIGHT};
        if (CheckCollisionPointRec(GetMousePosition(), area)) {
            SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                current = i;
            }
        }
    }
    if (ctx->actions->isPending()) {
        Rectangle undoArea = getUndoArea();
        if (CheckCollisionPointRec(GetMousePosition(), undoArea)) {
            SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                ctx->actions->undo();
            }
            // the click belongs to the undo bar so the tab below must not get it
            return;
        }
    }
    tabs[current]->updateColumn();
    tabs[current]->setBottomInset(BAR_HEIGHT);
    tabs[current]->update();
}

void MainScreen::draw() const {
    tabs[current]->draw();
    int me = ctx->session->getCurrent()->getId();
    float barY = colHeight - BAR_HEIGHT;
    float tabWidth = colWidth / TAB_COUNT;
    DrawRectangleRec(Rectangle{colX, barY, colWidth, BAR_HEIGHT}, Theme::get().card());
    DrawRectangleRec(Rectangle{colX, barY, colWidth, 1}, Theme::get().border());
    for (int i = 0; i < TAB_COUNT; i++) {
        Color color = Theme::get().secondaryText();
        if (i == current) {
            color = Theme::get().accent();
        }
        std::string name = TAB_NAMES[i];
        // the bell badge: unread notifications plus waiting follow requests
        if (i == 3) {
            int waiting = ctx->notifications->unreadFor(me) + ctx->graph->requestCount(me);
            if (waiting > 0) {
                name = name + " (" + std::to_string(waiting) + ")";
            }
        }
        if (i == 4) {
            int unread = ctx->chats->unreadFor(me);
            if (unread > 0) {
                name = name + " (" + std::to_string(unread) + ")";
            }
        }
        float x = colX + i * tabWidth + (tabWidth - measureLabel(name, 14)) / 2;
        drawLabel(name, x, barY + 20, 14, color);
    }
    if (ctx->actions->isPending()) {
        Rectangle area = getUndoArea();
        DrawRectangleRounded(area, 0.3f, 8, Theme::get().text());
        drawLabel("Post deleted", area.x + 16, area.y + 11, 16, Theme::get().card());
        std::string undoText = "UNDO " + std::to_string((int)ctx->actions->secondsLeft() + 1);
        drawLabel(undoText, area.x + area.width - 16 - measureLabel(undoText, 16), area.y + 11, 16, Theme::get().accent());
    }
}
