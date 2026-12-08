#include "models/Chat.h"

Chat::Chat() {
    id = 0;
    userA = 0;
    userB = 0;
    capacity = 8;
    count = 0;
    messages = new Message*[capacity];
}

Chat::~Chat() {
    for (int i = 0; i < count; i++) {
        delete messages[i];
    }
    delete[] messages;
}

void Chat::grow() {
    capacity = capacity * 2;
    Message** bigger = new Message*[capacity];
    for (int i = 0; i < count; i++) {
        bigger[i] = messages[i];
    }
    delete[] messages;
    messages = bigger;
}

void Chat::setBasics(int newId, int first, int second) {
    id = newId;
    userA = first;
    userB = second;
}

int Chat::getId() const {
    return id;
}

int Chat::getUserA() const {
    return userA;
}

int Chat::getUserB() const {
    return userB;
}

bool Chat::involves(int userId) const {
    return userId == userA || userId == userB;
}

int Chat::getOtherUser(int userId) const {
    if (userId == userA) {
        return userB;
    }
    return userA;
}

// the chat now owns the message
bool Chat::addMessage(Message* message) {
    if (message == nullptr) {
        return false;
    }
    if (count == capacity) {
        grow();
    }
    messages[count] = message;
    count++;
    return true;
}

int Chat::getMessageCount() const {
    return count;
}

Message* Chat::getMessage(int index) const {
    if (index < 0 || index >= count) {
        return nullptr;
    }
    return messages[index];
}

int Chat::maxMessageId() const {
    int biggest = 0;
    for (int i = 0; i < count; i++) {
        if (messages[i]->getId() > biggest) {
            biggest = messages[i]->getId();
        }
    }
    return biggest;
}

Time Chat::getLastTime() const {
    if (count == 0) {
        return Time(0);
    }
    return messages[count - 1]->getSentAt();
}

std::string Chat::getLastPreview() const {
    if (count == 0) {
        return "No messages yet";
    }
    return messages[count - 1]->getPreview();
}

int Chat::unreadFor(int userId) const {
    int total = 0;
    for (int i = 0; i < count; i++) {
        if (messages[i]->getSenderId() != userId && messages[i]->getStatus() != MESSAGE_SEEN) {
            total++;
        }
    }
    return total;
}

void Chat::markDelivered(int userId) {
    for (int i = 0; i < count; i++) {
        if (messages[i]->getSenderId() != userId) {
            messages[i]->advanceStatus(MESSAGE_DELIVERED);
        }
    }
}

void Chat::markSeen(int userId) {
    for (int i = 0; i < count; i++) {
        if (messages[i]->getSenderId() != userId) {
            messages[i]->advanceStatus(MESSAGE_SEEN);
        }
    }
}
