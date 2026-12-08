#pragma once
#include "models/TextMessage.h"
#include "ui/screens/Screen.h"
#include "ui/widgets/ScrollView.h"
#include "ui/widgets/TextBox.h"
#include "ui/widgets/Button.h"

// one conversation: bubbles on top and the message box at the bottom
class ChatScreen : public Screen {
private:
    int chatId;
    ScrollView scroll;
    TextBox input;
    Button sendButton;
    int shownCount;
    DrawContext makeContext() const;
    void sendTyped();
    void sendDroppedPicture();
public:
    ChatScreen(AppContext* context, int id);
    void update() override;
    void draw() const override;
};
