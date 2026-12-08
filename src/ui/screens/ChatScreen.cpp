#include "ui/screens/ChatScreen.h"
#include "services/ChatManager.h"
#include "services/UserManager.h"
#include "services/ImageStore.h"
#include "services/EditableImage.h"
#include "ui/widgets/Toast.h"
#include "models/TextMessage.h"
#include "core/Session.h"
#include "core/DrawHelper.h"
#include "core/Theme.h"

const float INPUT_BAR = 64;

ChatScreen::ChatScreen(AppContext* context, int id) : Screen(context, true),
    chatId(id),
    input("Message", TextMessage::MAX_LENGTH, false),
    sendButton("Send", true) {
    shownCount = 0;
    input.setFocused(true);
    scroll.scrollToEnd();
}

DrawContext ChatScreen::makeContext() const {
    DrawContext drawContext;
    drawContext.x = colX;
    drawContext.y = 0;
    drawContext.width = colWidth;
    drawContext.viewerId = ctx->session->getCurrent()->getId();
    drawContext.textures = ctx->images;
    drawContext.canDelete = false;
    drawContext.compact = false;
    return drawContext;
}

void ChatScreen::sendTyped() {
    int myId = ctx->session->getCurrent()->getId();
    if (input.getText().empty()) {
        return;
    }
    if (ctx->chats->sendText(chatId, myId, input.getText()) != nullptr) {
        input.clear();
        scroll.scrollToEnd();
    }
}

// a picture dropped on the window is sent as a photo message
void ChatScreen::sendDroppedPicture() {
    if (!IsFileDropped()) {
        return;
    }
    FilePathList files = LoadDroppedFiles();
    if (files.count > 0) {
        EditableImage picture;
        std::string name = "";
        if (picture.load(files.paths[0])) {
            name = ctx->images->saveImage(picture.getImage());
        }
        if (name.empty()) {
            ctx->toast->show("Could not send that picture");
        } else {
            ctx->chats->sendPhoto(chatId, ctx->session->getCurrent()->getId(), name);
            scroll.scrollToEnd();
        }
    }
    UnloadDroppedFiles(files);
}

void ChatScreen::update() {
    Chat* chat = ctx->chats->findById(chatId);
    if (chat == nullptr) {
        return;
    }
    int myId = ctx->session->getCurrent()->getId();
    // the chat is open so everything the other person sent counts as seen
    ctx->chats->openChat(chatId, myId);
    float viewTop = Screen::TOP_BAR_HEIGHT;
    float viewHeight = colHeight - viewTop - INPUT_BAR;
    scroll.setBounds(colX, viewTop, colWidth, viewHeight);
    input.setBounds(colX + 12, colHeight - INPUT_BAR + 10, colWidth - 108, 44);
    sendButton.setBounds(colX + colWidth - 88, colHeight - INPUT_BAR + 10, 76, 44);

    DrawContext drawContext = makeContext();
    float total = 16;
    for (int i = 0; i < chat->getMessageCount(); i++) {
        total += chat->getMessage(i)->getHeight(drawContext.width);
    }
    scroll.setContentHeight(total);
    // a new message scrolls the view to the end
    if (chat->getMessageCount() != shownCount) {
        shownCount = chat->getMessageCount();
        scroll.scrollToEnd();
    }
    scroll.update();
    input.update();
    sendButton.update();
    sendDroppedPicture();
    bool enter = input.isFocused() && IsKeyPressed(KEY_ENTER);
    if (sendButton.wasClicked() || enter) {
        sendTyped();
    }
}

void ChatScreen::draw() const {
    drawBackground();
    Chat* chat = ctx->chats->findById(chatId);
    int myId = ctx->session->getCurrent()->getId();
    std::string title = "Chat";
    if (chat != nullptr) {
        Account* other = ctx->users->findById(chat->getOtherUser(myId));
        if (other != nullptr) {
            title = other->getDisplayName();
        }
        DrawContext drawContext = makeContext();
        scroll.begin();
        float y = Screen::TOP_BAR_HEIGHT + 8 - scroll.getOffset();
        for (int i = 0; i < chat->getMessageCount(); i++) {
            Message* message = chat->getMessage(i);
            float height = message->getHeight(drawContext.width);
            if (y + height > 0 && y < colHeight) {
                message->draw(drawContext, y, message->getSenderId() == myId);
            }
            y += height;
        }
        if (chat->getMessageCount() == 0) {
            drawLabel("Say hello! You can also drop a picture here.", colX + 16, Screen::TOP_BAR_HEIGHT + 20, 15, Theme::get().secondaryText());
        }
        scroll.end();
        scroll.draw();
    }
    DrawRectangleRec(Rectangle{colX, colHeight - INPUT_BAR, colWidth, INPUT_BAR}, Theme::get().card());
    DrawRectangleRec(Rectangle{colX, colHeight - INPUT_BAR, colWidth, 1}, Theme::get().border());
    input.draw();
    sendButton.draw();
    drawTopBar(title);
}
