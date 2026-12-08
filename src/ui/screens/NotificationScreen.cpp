#include "ui/screens/NotificationScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/ProfileScreen.h"
#include "ui/screens/PostDetailScreen.h"
#include "services/UserManager.h"
#include "services/PostManager.h"
#include "services/SocialGraph.h"
#include "services/NotificationManager.h"
#include "services/VisibilityRule.h"
#include "core/Session.h"
#include "core/DrawHelper.h"
#include "core/Theme.h"

const float NOTE_ROW = 64;

NotificationScreen::NotificationScreen(AppContext* context) : Screen(context, false),
    markAllButton("Mark all read", false),
    clearButton("Clear all", false) {
    capacity = ctx->users->getCount() + 1;
    requestIds = new int[capacity];
    requestCount = 0;
}

NotificationScreen::~NotificationScreen() {
    delete[] requestIds;
}

// the target says where to go and this screen opens it
void NotificationScreen::openTarget(int row) {
    int me = ctx->session->getCurrent()->getId();
    Notification* note = ctx->notifications->getFor(me, row - requestCount);
    if (note == nullptr) {
        return;
    }
    ctx->notifications->markRead(note);
    Target target = note->getTarget();
    if (target.kind == TARGET_POST) {
        Post* post = ctx->posts->findById(target.id);
        if (post != nullptr && ctx->visibility->canSeePost(*post, me)) {
            ctx->screens->push(new PostDetailScreen(ctx, target.id));
        }
    } else if (target.kind == TARGET_PROFILE) {
        Account* person = ctx->users->findById(target.id);
        if (person != nullptr) {
            ctx->screens->push(new ProfileScreen(ctx, person, true));
        }
    }
}

void NotificationScreen::update() {
    int me = ctx->session->getCurrent()->getId();
    float half = (colWidth - 40) / 2;
    markAllButton.setBounds(colX + 16, Screen::TOP_BAR_HEIGHT + 8, half, 36);
    clearButton.setBounds(colX + 24 + half, Screen::TOP_BAR_HEIGHT + 8, half, 36);
    float listTop = Screen::TOP_BAR_HEIGHT + 52;
    scroll.setBounds(colX, listTop, colWidth, colHeight - listTop - bottomInset);
    requestCount = ctx->graph->getRequests(me, requestIds, capacity);
    int rows = requestCount + ctx->notifications->countFor(me);
    scroll.setContentHeight(rows * NOTE_ROW);
    scroll.update();
    markAllButton.update();
    clearButton.update();
    if (markAllButton.wasClicked()) {
        ctx->notifications->markAllRead(me);
    }
    if (clearButton.wasClicked()) {
        ctx->notifications->clearFor(me);
    }
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || !scroll.isHovered()) {
        return;
    }
    Vector2 mouse = GetMousePosition();
    int row = (int)((mouse.y - listTop + scroll.getOffset()) / NOTE_ROW);
    if (row < 0 || row >= rows) {
        return;
    }
    float rowY = listTop + row * NOTE_ROW - scroll.getOffset();
    if (row < requestCount) {
        Rectangle acceptArea = {colX + colWidth - 176, rowY + 16, 76, 32};
        Rectangle declineArea = {colX + colWidth - 92, rowY + 16, 76, 32};
        if (CheckCollisionPointRec(mouse, acceptArea)) {
            ctx->graph->accept(requestIds[row], me);
        } else if (CheckCollisionPointRec(mouse, declineArea)) {
            ctx->graph->decline(requestIds[row], me);
        } else {
            Account* person = ctx->users->findById(requestIds[row]);
            if (person != nullptr) {
                ctx->screens->push(new ProfileScreen(ctx, person, true));
            }
        }
        return;
    }
    openTarget(row);
}

void NotificationScreen::draw() const {
    drawBackground();
    int me = ctx->session->getCurrent()->getId();
    float listTop = Screen::TOP_BAR_HEIGHT + 52;
    scroll.begin();
    for (int i = 0; i < requestCount; i++) {
        float y = listTop + i * NOTE_ROW - scroll.getOffset();
        Account* person = ctx->users->findById(requestIds[i]);
        std::string name = "Unknown";
        if (person != nullptr) {
            name = person->getDisplayName();
        }
        drawAvatar(colX + 36, y + 32, 20, name, requestIds[i]);
        drawLabel(name, colX + 68, y + 12, 16, Theme::get().text());
        drawLabel("wants to follow you", colX + 68, y + 34, 13, Theme::get().secondaryText());
        Rectangle acceptArea = {colX + colWidth - 176, y + 16, 76, 32};
        Rectangle declineArea = {colX + colWidth - 92, y + 16, 76, 32};
        DrawRectangleRounded(acceptArea, 0.35f, 8, Theme::get().accent());
        drawLabel("Accept", acceptArea.x + (76 - measureLabel("Accept", 14)) / 2, y + 24, 14, Theme::get().onAccent());
        DrawRectangleRoundedLinesEx(declineArea, 0.35f, 8, 1.5f, Theme::get().border());
        drawLabel("Decline", declineArea.x + (76 - measureLabel("Decline", 14)) / 2, y + 24, 14, Theme::get().text());
    }
    int total = ctx->notifications->countFor(me);
    for (int i = 0; i < total; i++) {
        Notification* note = ctx->notifications->getFor(me, i);
        float y = listTop + (requestCount + i) * NOTE_ROW - scroll.getOffset();
        if (!note->isRead()) {
            DrawRectangleRec(Rectangle{colX, y, colWidth, NOTE_ROW}, Theme::get().subtleBackground());
            DrawCircleV(Vector2{colX + colWidth - 20, y + 32}, 5, Theme::get().accent());
        }
        Account* actor = ctx->users->findById(note->getActorId());
        std::string name = "Someone";
        if (actor != nullptr) {
            name = actor->getDisplayName();
        }
        drawAvatar(colX + 36, y + 32, 20, name, note->getActorId());
        float used = drawWrapped(note->getText(name), colX + 68, y + 8, colWidth - 110, 15, Theme::get().text());
        drawLabel(note->getCreatedAt().toLabel(), colX + 68, y + 10 + used, 12, Theme::get().secondaryText());
        DrawRectangleRec(Rectangle{colX, y + NOTE_ROW - 1, colWidth, 1}, Theme::get().border());
    }
    if (requestCount + total == 0) {
        drawLabel("No notifications yet", colX + 16, listTop + 24, 16, Theme::get().secondaryText());
    }
    scroll.end();
    scroll.draw();
    drawTopBar("Notifications");
    markAllButton.draw();
    clearButton.draw();
}
