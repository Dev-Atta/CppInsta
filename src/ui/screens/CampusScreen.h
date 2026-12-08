#pragma once
#include "ui/screens/Screen.h"
#include "ui/screens/PostList.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/TextBox.h"
#include "ui/widgets/ScrollView.h"

// campus life in one place: notices, lost and found and study groups
class CampusScreen : public Screen {
private:
    static const int TAB_NOTICES = 0;
    static const int TAB_LOST = 1;
    static const int TAB_GROUPS = 2;
    int tab;
    Button noticesButton;
    Button lostButton;
    Button groupsButton;
    Button* tabButtons[3];
    PostList list;
    TextBox groupName;
    Button createButton;
    ScrollView groupScroll;

    // the groups of the viewer, borrowed from GroupManager
    int groupIds[50];
    int groupCount;
    void fillPosts(int kindTag);
    void fillGroups();
    void updateGroups();
    void drawGroups() const;
public:
    CampusScreen(AppContext* context);
    void update() override;
    void draw() const override;
};
