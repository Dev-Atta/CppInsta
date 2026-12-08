#include "services/ChatManager.h"
#include "services/UserManager.h"
#include "services/FileManager.h"
#include "core/BinaryIO.h"
#include "models/TextMessage.h"
#include "models/PhotoMessage.h"
#include "raylib.h"
#include <fstream>

const double ChatManager::REPLY_DELAY = 1.5;

ChatManager::ChatManager() {
    capacity = 8;
    count = 0;
    chats = new Chat*[capacity];
    damaged = false;
    bus = nullptr;
    users = nullptr;
    replyChatId = 0;
    replyAt = 0;
    replyCount = 0;
}

ChatManager::~ChatManager() {
    clear();
    delete[] chats;
}

void ChatManager::setBus(EventBus* newBus) {bus = newBus;}

void ChatManager::setUsers(const UserManager* userManager) {users = userManager;}

void ChatManager::grow() {
    capacity = capacity * 2;
    Chat** bigger = new Chat*[capacity];
    for (int i = 0; i < count; i++) {
        bigger[i] = chats[i];
    }
    delete[] chats;
    chats = bigger;
}

void ChatManager::add(Chat* chat) {
    if (count == capacity) {
        grow();
    }
    chats[count] = chat;
    count++;
}

int ChatManager::nextChatId() const {
    int biggest = 0;
    for (int i = 0; i < count; i++) {
        if (chats[i]->getId() > biggest) {biggest = chats[i]->getId();}
    }
    return biggest + 1;
}

int ChatManager::nextMessageId() const {
    int biggest = 0;
    for (int i = 0; i < count; i++) {
        if (chats[i]->maxMessageId() > biggest) {biggest = chats[i]->maxMessageId();}
    }
    return biggest + 1;
}

void ChatManager::publish(int actorId, int ownerId, int chatId) const {
    if (bus != nullptr) {
        Event event = {EVENT_MESSAGE, actorId, ownerId, chatId, Time::now()};
        bus->publish(event);
    }
}

int ChatManager::getCount() const {return count;}

Chat* ChatManager::getAt(int index) const {
    if (index < 0 || index >= count) {
        return nullptr;
    }
    return chats[index];
}

Chat* ChatManager::findById(int id) const {
    for (int i = 0; i < count; i++) {
        if (chats[i]->getId() == id) {return chats[i];}
    }
    return nullptr;
}

Chat* ChatManager::findBetween(int first, int second) const {
    for (int i = 0; i < count; i++) {
        if (chats[i]->involves(first) && chats[i]->involves(second)) {return chats[i];}
    }
    return nullptr;
}

Chat* ChatManager::getOrCreate(int first, int second) {
    Chat* chat = findBetween(first, second);
    if (chat != nullptr) {
        return chat;
    }
    chat = new Chat();
    chat->setBasics(nextChatId(), first, second);
    add(chat);
    save();
    return chat;
}

Message* ChatManager::sendText(int chatId, int senderId, const std::string& text) {
    Chat* chat = findById(chatId);
    if (chat == nullptr) {
        return nullptr;
    }
    TextMessage* message = new TextMessage();
    message->setBasics(nextMessageId(), chatId, senderId, Time::now());
    if (!message->setText(text)) {
        delete message;
        return nullptr;
    }
    chat->addMessage(message);
    int otherId = chat->getOtherUser(senderId);
    publish(senderId, otherId, chatId);
    //bot jawab ready karta hai
    Account* other = nullptr;
    if (users != nullptr) {
        other = users->findById(otherId);
    }
    if (other != nullptr && other->getTypeTag() == 5) {
        replyChatId = chatId;
        replyAt = GetTime() + REPLY_DELAY;
        chat->markDelivered(otherId);
    }
    save();
    return message;
}

Message* ChatManager::sendPhoto(int chatId, int senderId, const std::string& imageName) {
    Chat* chat = findById(chatId);
    if (chat == nullptr || imageName.empty()) {return nullptr;}
    PhotoMessage* message = new PhotoMessage();
    message->setBasics(nextMessageId(), chatId, senderId, Time::now());
    message->setImageName(imageName);
    chat->addMessage(message);
    publish(senderId, chat->getOtherUser(senderId), chatId);
    save();
    return message;
}

//after the delay the bot sends one of a few fixed answers and reads the message
void ChatManager::update() {
    if (replyChatId == 0 || GetTime() < replyAt) {return;}
    Chat* chat = findById(replyChatId);
    replyChatId = 0;
    if (chat == nullptr || users == nullptr) {
        return;
    }
    int botId = 0;
    if (users->findById(chat->getUserA()) != nullptr && users->findById(chat->getUserA())->getTypeTag() == 5) {botId = chat->getUserA();} else {
        botId = chat->getUserB();
    }
    const char* answers[4] = {"Nice! Tell me more.", "That sounds good.", "Interesting, I had not thought of that.", "Haha, really?"};
    TextMessage* message = new TextMessage();
    message->setBasics(nextMessageId(), chat->getId(), botId, Time::now());
    message->setText(answers[replyCount % 4]);
    replyCount++;
    chat->addMessage(message);
    chat->markSeen(botId);
    publish(botId, chat->getOtherUser(botId), chat->getId());
    save();
}

void ChatManager::openChat(int chatId, int userId) {
    Chat* chat = findById(chatId);
    if (chat == nullptr) {
        return;
    }
    if (chat->unreadFor(userId) > 0) {
        chat->markSeen(userId);
        save();
    }
}

int ChatManager::unreadFor(int userId) const {
    int total = 0;
    for (int i = 0; i < count; i++) {
        if (chats[i]->involves(userId)) {total += chats[i]->unreadFor(userId);}
    }
    return total;
}

//a deleted account takes its chats with it
void ChatManager::onEvent(const Event& event) {
    if (event.type != EVENT_ACCOUNT_DELETED) {
        return;
    }
    int i = 0;
    while (i < count) {
        if (chats[i]->involves(event.actorId)) {
            delete chats[i];
            for (int j = i; j < count - 1; j++) {
                chats[j] = chats[j + 1];
            }
            count--;
        } else {
            i++;
        }
    }
    save();
}

const std::string& ChatManager::getLastError() const {return lastError;}

bool ChatManager::isDamaged() const {return damaged;}

bool ChatManager::saveChats() {
    std::string tempPath = FileManager::dataPath("chats.tmp");
    std::ofstream out(tempPath, std::ios::binary);
    if (!out) {
        return false;
    }
    FileManager::writeHeader(out, count);
    for (int i = 0; i < count; i++) {
        //a chat record holds only the id and the two users
        out.put(1);
        writeInt(out, 12);
        writeInt(out, chats[i]->getId());
        writeInt(out, chats[i]->getUserA());
        writeInt(out, chats[i]->getUserB());
    }
    out.close();
    if (!out) {
        return false;
    }
    FileManager::replaceFile(tempPath, FileManager::dataPath("chats.dat"));
    return true;
}

bool ChatManager::saveMessages() {
    std::string tempPath = FileManager::dataPath("messages.tmp");
    std::ofstream out(tempPath, std::ios::binary);
    if (!out) {
        return false;
    }
    int total = 0;
    for (int i = 0; i < count; i++) {
        total += chats[i]->getMessageCount();
    }
    FileManager::writeHeader(out, total);
    for (int i = 0; i < count; i++) {
        for (int m = 0; m < chats[i]->getMessageCount(); m++) {
            Message* message = chats[i]->getMessage(m);
            FileManager::writeRecord(out, message->getKindTag(), *message);
        }
    }
    out.close();
    if (!out) {
        return false;
    }
    FileManager::replaceFile(tempPath, FileManager::dataPath("messages.dat"));
    return true;
}

bool ChatManager::save() {
    if (damaged) {
        return false;
    }
    if (!saveChats() || !saveMessages()) {
        lastError = "Could not write chats.dat or messages.dat";
        return false;
    }
    return true;
}

bool ChatManager::loadMessages() {
    std::string path = FileManager::dataPath("messages.dat");
    if (!FileManager::exists(path)) {return true;}
    std::ifstream in(path, std::ios::binary);
    int total = 0;
    bool ok = in && FileManager::readHeader(in, total);
    for (int i = 0; ok && i < total; i++) {
        int tag = 0;
        int size = 0;
        ok = FileManager::readRecordHead(in, tag, size);
        if (!ok) {
            break;
        }
        std::streampos start = in.tellg();
        Message* message = nullptr;
        if (tag == 1) {
            message = new TextMessage();
        } else if (tag == 2) {
            message = new PhotoMessage();
        }
        if (message == nullptr) {
            ok = false;
            break;
        }
        ok = message->read(in) && FileManager::sizeMatches(in, start, size);
        Chat* chat = nullptr;
        if (ok) {
            chat = findById(message->getChatId());
        }
        if (chat == nullptr) {
            delete message;
            ok = false;
            break;
        }
        chat->addMessage(message);
    }
    return ok;
}

bool ChatManager::load() {
    clear();
    std::string path = FileManager::dataPath("chats.dat");
    bool ok = true;
    if (FileManager::exists(path)) {
        std::ifstream in(path, std::ios::binary);
        int total = 0;
        ok = in && FileManager::readHeader(in, total);
        for (int i = 0; ok && i < total; i++) {
            int tag = 0;
            int size = 0;
            ok = FileManager::readRecordHead(in, tag, size);
            if (!ok || tag != 1 || size != 12) {
                ok = false;
                break;
            }
            int chatId = 0;
            int first = 0;
            int second = 0;
            if (!readInt(in, chatId) || !readInt(in, first) || !readInt(in, second)) {
                ok = false;
                break;
            }
            Chat* chat = new Chat();
            chat->setBasics(chatId, first, second);
            add(chat);
        }
    }
    if (ok) {
        ok = loadMessages();
    }
    if (!ok) {
        clear();
        damaged = true;
        lastError = "chats.dat or messages.dat is damaged";
        return false;
    }
    return true;
}

void ChatManager::startEmpty() {
    FileManager::moveAside(FileManager::dataPath("chats.dat"));
    if (FileManager::exists(FileManager::dataPath("messages.dat"))) {FileManager::moveAside(FileManager::dataPath("messages.dat"));}
    clear();
    damaged = false;
}

void ChatManager::clear() {
    for (int i = 0; i < count; i++) {
        delete chats[i];
    }
    count = 0;
}
