#include "ui/screens/CampusScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/GroupScreen.h"
#include "services/PostManager.h"
#include "services/GroupManager.h"
#include "services/VisibilityRule.h"
#include "services/NewestFirst.h"
#include "ui/widgets/Toast.h"
#include "core/Session.h"
#include "core/DrawHelper.h"
#include "core/Theme.h"

const float GROUP_ROW = 60;
const float TAB_AREA = 52;
const float CREATE_AREA = 60;

CampusScreen::CampusScreen(AppContext* context) : Screen(context, true),
    noticesButton("Notices", true),
    lostButton("Lost & found", false),
    groupsButton("Study groups", false),
    list(context),
    groupName("New group name", StudyGroup::MAX_NAME, false),
    createButton("Create", true) {
    tabButtons[0] = &noticesButton;
    tabButtons[1] = &lostButton;
    tabButtons[2] = &groupsButton;
    tab = TAB_NOTICES;
    groupCount = 0;
}

// shows only posts of one kind that the viewer may see
void CampusScreen::fillPosts(int kindTag) {
    static NewestFirst newest;
    int myId = ctx->session->getCurrent()->getId();
    ctx->posts->sortPosts(newest);
    list.clear();
    for (int i = 0; i < ctx->posts->getCount(); i++) {
        Post* post = ctx->posts->getAt(i);
        if (post->getKindTag() == kindTag && !post->isHidden() && ctx->visibility->canSeePost(*post, myId)) {
            list.add(post);
        }
    }
}

void CampusScreen::fillGroups() {
    int myId = ctx->session->getCurrent()->getId();
    groupCount = 0;
    for (int i = 0; i < ctx->groups->getCount() && groupCount < 50; i++) {
        if (ctx->groups->getAt(i)->isMember(myId)) {
            groupIds[groupCount] = ctx->groups->getAt(i)->getId();
            groupCount++;
        }
    }
}

void CampusScreen::updateGroups() {
    float top = Screen::TOP_BAR_HEIGHT + TAB_AREA;
    groupName.setBounds(colX + 16, top + 8, colWidth - 128, 44);
    createButton.setBounds(colX + colWidth - 100, top + 8, 84, 44);
    float listTop = top + CREATE_AREA;
    groupScroll.setBounds(colX, listTop, colWidth, colHeight - listTop - bottomInset);
    groupName.update();
    createButton.update();
    if (createButton.wasClicked()) {
        StudyGroup* group = ctx->groups->create(groupName.getText(), ctx->session->getCurrent()->getId());
        if (group == nullptr) {
            ctx->toast->show("Group name must be 1-30 characters");
        } else {
            groupName.clear();
            ctx->screens->push(new GroupScreen(ctx, group->getId()));
            return;
        }
    }
    fillGroups();
    groupScroll.setContentHeight(groupCount * GROUP_ROW);
    groupScroll.update();
    if (!groupScroll.isHovered()) {
        return;
    }
    int row = (int)((GetMousePosition().y - listTop + groupScroll.getOffset()) / GROUP_ROW);
    if (row >= 0 && row < groupCount) {
        SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            ctx->screens->push(new GroupScreen(ctx, groupIds[row]));
        }
    }
}

void CampusScreen::update() {
    float tabWidth = (colWidth - 32 - 20) / 3;
    for (int i = 0; i < 3; i++) {
        tabButtons[i]->setBounds(colX + 16 + i * (tabWidth + 10), Screen::TOP_BAR_HEIGHT + 8, tabWidth, 36);
        tabButtons[i]->setPrimary(i == tab);
        tabButtons[i]->update();
        if (tabButtons[i]->wasClicked()) {
            tab = i;
        }
    }
    if (tab == TAB_GROUPS) {
        updateGroups();
        return;
    }
    float listTop = Screen::TOP_BAR_HEIGHT + TAB_AREA;
    list.layout(colX, listTop, colWidth, colHeight - listTop - bottomInset);
    if (tab == TAB_NOTICES) {
        fillPosts(5);
    } else {
        fillPosts(6);
    }
    list.update();
}

void CampusScreen::drawGroups() const {
    float listTop = Screen::TOP_BAR_HEIGHT + TAB_AREA + CREATE_AREA;
    groupScroll.begin();
    for (int i = 0; i < groupCount; i++) {
        StudyGroup* group = ctx->groups->findById(groupIds[i]);
        if (group == nullptr) {
            continue;
        }
        float y = listTop + i * GROUP_ROW - groupScroll.getOffset();
        drawLabel(group->getName(), colX + 16, y + 10, 18, Theme::get().text());
        drawLabel(std::to_string(group->getMemberCount()) + " members", colX + 16, y + 34, 14, Theme::get().secondaryText());
        DrawRectangleRec(Rectangle{colX + 16, y + GROUP_ROW - 1, colWidth - 32, 1}, Theme::get().border());
    }
    if (groupCount == 0) {
        drawLabel("You are not in a study group yet", colX + 16, listTop + 20, 16, Theme::get().secondaryText());
    }
    groupScroll.end();
    groupScroll.draw();
}

void CampusScreen::draw() const {
    drawBackground();
    if (tab == TAB_GROUPS) {
        drawGroups();
        DrawRectangleRec(Rectangle{colX, Screen::TOP_BAR_HEIGHT + TAB_AREA, colWidth, CREATE_AREA}, Theme::get().background());
        groupName.draw();
        createButton.draw();
    } else {
        if (list.getCount() == 0) {
            std::string empty = "No notices yet";
            if (tab == TAB_LOST) {
                empty = "Nothing lost or found. Use the Post tab and pick Lost.";
            }
            drawLabel(empty, colX + 16, Screen::TOP_BAR_HEIGHT + TAB_AREA + 24, 16, Theme::get().secondaryText());
        }
        list.draw();
    }
    drawTopBar("Campus");
    DrawRectangleRec(Rectangle{colX, (float)Screen::TOP_BAR_HEIGHT, colWidth, TAB_AREA - 1}, Theme::get().background());
    for (int i = 0; i < 3; i++) {
        tabButtons[i]->draw();
    }
}
