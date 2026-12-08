#pragma once
#include "ui/screens/Screen.h"
#include "ui/widgets/ScrollView.h"
#include "models/Chat.h"

// the Chats tab: one row for every chat of the signed in account
class ChatListScreen : public Screen {
private:
    ScrollView scroll;

    // the chats are only borrowed from ChatManager
    Chat** rows;
    int rowCount;
    int capacity;
    void fillRows();

    // private and never written so a screen cannot be copied
    ChatListScreen(const ChatListScreen& other);
    ChatListScreen& operator=(const ChatListScreen& other);
public:
    ChatListScreen(AppContext* context);
    ~ChatListScreen() override;
    void update() override;
    void draw() const override;
};
