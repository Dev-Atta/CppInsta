#pragma once
#include "ui/screens/Screen.h"
#include "ui/screens/PostList.h"
#include "ui/widgets/Button.h"
#include "models/Account.h"
#include "services/NewestFirst.h"

// shows any account: your own on the profile tab or someone else's when opened from a post
class ProfileScreen : public Screen {
private:
    Account* owner;
    PostList list;
    NewestFirst newest;
    Button followButton;
    Button blockButton;
    Button muteButton;
    Button restrictButton;
    Button privateButton;
    Button editButton;
    Button settingsButton;
    Button messageButton;
    Button joinButton;
    bool isMe() const;
    bool canSeeContent() const;
    bool isBlockedPair() const;
    float getBioHeight() const;
    std::string getBadgeText() const;
    float getHeaderHeight() const;
    void layoutButtons(float top);
    void updateButtons();
    void updateTexts();
public:
    ProfileScreen(AppContext* context, Account* account, bool showBack);
    void update() override;
    void draw() const override;
};
