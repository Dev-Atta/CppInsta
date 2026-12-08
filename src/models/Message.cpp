#include "models/Message.h"
#include "core/BinaryIO.h"
#include "core/DrawHelper.h"
#include "core/Theme.h"

Message::Message() {
    id = 0;
    chatId = 0;
    senderId = 0;
    status = MESSAGE_SENT;
}

void Message::setBasics(int newId, int newChatId, int newSenderId, Time sent) {
    id = newId;
    chatId = newChatId;
    senderId = newSenderId;
    sentAt = sent;
}

int Message::getId() const {
    return id;
}

int Message::getChatId() const {
    return chatId;
}

int Message::getSenderId() const {
    return senderId;
}

Time Message::getSentAt() const {
    return sentAt;
}

int Message::getStatus() const {
    return status;
}

bool Message::advanceStatus(int newStatus) {
    if (newStatus <= status || newStatus > MESSAGE_SEEN) {
        return false;
    }
    status = newStatus;
    return true;
}

// bubble aur status line ke liye thori si jagah
float Message::getHeight(float width) const {
    return getBubbleHeight(width * 0.7f) + 28;
}

float Message::draw(const DrawContext& ctx, float y, bool mine) const {
    float maxWidth = ctx.width * 0.7f;
    float bubbleWidth = getBubbleWidth(maxWidth);
    float bubbleHeight = getBubbleHeight(maxWidth);
    float bubbleX = ctx.x + 12;
    if (mine) {
        bubbleX = ctx.x + ctx.width - 12 - bubbleWidth;
    }
    Rectangle area = {bubbleX, y + 4, bubbleWidth, bubbleHeight};
    Color fill = Theme::get().subtleBackground();
    if (mine) {
        fill = Theme::get().accent();
    }
    DrawRectangleRounded(area, 0.25f, 8, fill);
    drawBubble(ctx, area, mine);
    // only your own messages show how far they got
    if (mine) {
        std::string label = "Sent";
        if (status == MESSAGE_DELIVERED) {
            label = "Delivered";
        } else if (status == MESSAGE_SEEN) {
            label = "Seen";
        }
        drawLabel(label, ctx.x + ctx.width - 12 - measureLabel(label, 12), y + 8 + bubbleHeight, 12, Theme::get().secondaryText());
    }
    return getHeight(ctx.width);
}

void Message::write(std::ostream& out) const {
    writeInt(out, id);
    writeInt(out, chatId);
    writeInt(out, senderId);
    writeLong(out, sentAt.getSeconds());
    writeInt(out, status);
}

bool Message::read(std::istream& in) {
    long seconds = 0;
    if (!readInt(in, id) || !readInt(in, chatId) || !readInt(in, senderId) || !readLong(in, seconds) || !readInt(in, status)) {
        return false;
    }
    sentAt = Time(seconds);
    return true;
}
