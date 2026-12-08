#pragma once
#include <string>
#include "models/Chat.h"
#include "core/EventBus.h"
#include "core/EventListener.h"

class UserManager;

//owns every chat and saves them in chats.dat and messages.dat
class ChatManager : public EventListener {
private:
    //OWNS every chat in chats[] and deletes them
    Chat** chats;
    int count;
    int capacity;
    bool damaged;
    std::string lastError;
    EventBus* bus;
    const UserManager* users;

    //the practice partner answers once this moment has passed
    int replyChatId;
    double replyAt;
    int replyCount;
    void grow();
    void add(Chat* chat);
    int nextChatId() const;
    int nextMessageId() const;
    void publish(int actorId, int ownerId, int chatId) const;
    bool saveChats();
    bool saveMessages();
    bool loadMessages();

    //private and never written so a manager cannot be copied
    ChatManager(const ChatManager& other);
    ChatManager& operator=(const ChatManager& other);
public:
    static const double REPLY_DELAY;
    ChatManager();
    ~ChatManager() override;
    void setBus(EventBus* newBus);
    void setUsers(const UserManager* userManager);
    int getCount() const;
    Chat* getAt(int index) const;
    Chat* findById(int id) const;
    Chat* findBetween(int first, int second) const;
    Chat* getOrCreate(int first, int second);

    //returns the new message or nullptr when the text is not valid
    Message* sendText(int chatId, int senderId, const std::string& text);
    Message* sendPhoto(int chatId, int senderId, const std::string& imageName);

    //the practice partner answers a little after a message was sent to it
    void update();

    //opening a chat makes the other person's messages seen
    void openChat(int chatId, int userId);
    int unreadFor(int userId) const;
    void onEvent(const Event& event) override;
    const std::string& getLastError() const;
    bool isDamaged() const;
    bool save();
    bool load();
    void startEmpty();
    void clear();
};
