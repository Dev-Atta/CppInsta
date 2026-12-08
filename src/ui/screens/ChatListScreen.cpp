#include "ui/screens/ChatListScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/ChatScreen.h"
#include "services/ChatManager.h"
#include "services/UserManager.h"
#include "services/SocialGraph.h"
#include "core/Session.h"
#include "core/DrawHelper.h"
#include "core/Theme.h"

const float CHAT_ROW = 70;

ChatListScreen::ChatListScreen(AppContext* context) : Screen(context, false) {
    capacity = 8;
    rowCount = 0;
    rows = new Chat*[capacity];
}

ChatListScreen::~ChatListScreen() {
    delete[] rows;
}

// newest chats first and chats with a blocked person are left out
void ChatListScreen::fillRows() {
    int myId = ctx->session->getCurrent()->getId();
    // everyone can try chats with the practice partner so that chat is made on demand
    Account* bot = ctx->users->findByUsername("partner");
    if (bot != nullptr) {
        ctx->chats->getOrCreate(myId, bot->getId());
    }
    rowCount = 0;
    for (int i = ctx->chats->getCount() - 1; i >= 0; i--) {
        Chat* chat = ctx->chats->getAt(i);
        if (!chat->involves(myId) || ctx->graph->isBlocked(myId, chat->getOtherUser(myId))) {
            continue;
        }
        if (rowCount == capacity) {
            capacity = capacity * 2;
            Chat** bigger = new Chat*[capacity];
            for (int j = 0; j < rowCount; j++) {
                bigger[j] = rows[j];
            }
            delete[] rows;
            rows = bigger;
        }
        rows[rowCount] = chat;
        rowCount++;
    }
}

void ChatListScreen::update() {
    float viewTop = Screen::TOP_BAR_HEIGHT;
    scroll.setBounds(colX, viewTop, colWidth, colHeight - viewTop - bottomInset);
    fillRows();
    scroll.setContentHeight(rowCount * CHAT_ROW);
    scroll.update();
    if (!scroll.isHovered()) {
        return;
    }
    int row = (int)((GetMousePosition().y - viewTop + scroll.getOffset()) / CHAT_ROW);
    if (row >= 0 && row < rowCount) {
        SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            ctx->screens->push(new ChatScreen(ctx, rows[row]->getId()));
        }
    }
}

void ChatListScreen::draw() const {
    drawBackground();
    int myId = ctx->session->getCurrent()->getId();
    scroll.begin();
    for (int i = 0; i < rowCount; i++) {
        float y = Screen::TOP_BAR_HEIGHT + i * CHAT_ROW - scroll.getOffset();
        Account* other = ctx->users->findById(rows[i]->getOtherUser(myId));
        std::string name = "Unknown";
        if (other != nullptr) {
            name = other->getDisplayName();
        }
        drawAvatar(colX + 40, y + 35, 22, name, rows[i]->getOtherUser(myId));
        drawLabel(name, colX + 76, y + 14, 17, Theme::get().text());
        drawLabel(rows[i]->getLastPreview(), colX + 76, y + 40, 14, Theme::get().secondaryText());
        int unread = rows[i]->unreadFor(myId);
        if (unread > 0) {
            std::string number = std::to_string(unread);
            DrawCircleV(Vector2{colX + colWidth - 32, y + 35}, 12, Theme::get().accent());
            drawLabel(number, colX + colWidth - 32 - measureLabel(number, 14) / 2, y + 28, 14, Theme::get().onAccent());
        }
        DrawRectangleRec(Rectangle{colX + 76, y + CHAT_ROW - 1, colWidth - 76, 1}, Theme::get().border());
    }
    scroll.end();
    scroll.draw();
    drawTopBar("Chats");
}
