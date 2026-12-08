#pragma once
#include "ui/screens/Screen.h"
#include "ui/screens/PostList.h"
#include "ui/widgets/TextBox.h"
#include "ui/widgets/Button.h"
#include "services/NewestFirst.h"

// one study group: its members at the top and the group only feed under them
class GroupScreen : public Screen {
private:
    int groupId;
    PostList list;
    NewestFirst newest;
    TextBox addBox;
    Button addButton;
    TextBox postBox;
    Button postButton;
    Button leaveButton;
    bool canManage() const;
    float getHeaderHeight() const;
    void fillList();
    void handleMemberClicks(float top);
    void postMessage();
public:
    GroupScreen(AppContext* context, int id);
    void update() override;
    void draw() const override;
};
