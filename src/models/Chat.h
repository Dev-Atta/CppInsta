#pragma once
#include <string>
#include "models/Message.h"

// a conversation between two accounts that owns its messages
class Chat {
private:
    int id;
    int userA;
    int userB;

    // messages array ke saare messages ye chat own karti hai aur delete bhi karti hai
    Message** messages;
    int count;
    int capacity;
    void grow();

    // private and never written so a chat cannot be copied
    Chat(const Chat& other);
    Chat& operator=(const Chat& other);
public:
    Chat();
    ~Chat();
    void setBasics(int newId, int first, int second);
    int getId() const;
    int getUserA() const;
    int getUserB() const;
    bool involves(int userId) const;
    int getOtherUser(int userId) const;

    bool addMessage(Message* message);
    int getMessageCount() const;
    Message* getMessage(int index) const;
    int maxMessageId() const;
    Time getLastTime() const;
    std::string getLastPreview() const;

    // doosre bande ke woh messages jo is user ne abhi tak nahi kholay
    int unreadFor(int userId) const;

    // moves the other persons messages forward to delivered or seen
    void markDelivered(int userId);
    void markSeen(int userId);
};
