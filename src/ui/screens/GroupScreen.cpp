#include "ui/screens/GroupScreen.h"
#include "ui/screens/ScreenManager.h"
#include "services/GroupManager.h"
#include "services/PostManager.h"
#include "services/UserManager.h"
#include "services/PostFactory.h"
#include "models/TextPost.h"
#include "ui/widgets/Toast.h"
#include "core/Session.h"
#include "core/DrawHelper.h"
#include "core/Theme.h"

const float MEMBER_ROW = 36;

GroupScreen::GroupScreen(AppContext* context, int id) : Screen(context, true),
    groupId(id),
    list(context),
    addBox("Add by username", 20, false),
    addButton("Add", false),
    postBox("Write to the group", TextPost::MAX_LENGTH, false),
    postButton("Post", true),
    leaveButton("Leave group", false) {
}

bool GroupScreen::canManage() const {
    StudyGroup* group = ctx->groups->findById(groupId);
    return group != nullptr && group->getRole(ctx->session->getCurrent()->getId()) >= ROLE_MODERATOR;
}

// title row, one row per member, the add box for managers, the post box and the leave button
float GroupScreen::getHeaderHeight() const {
    StudyGroup* group = ctx->groups->findById(groupId);
    if (group == nullptr) {
        return 0;
    }
    float height = 36 + group->getMemberCount() * MEMBER_ROW + 8;
    if (canManage()) {
        height += 54;
    }
    return height + 54 + 54;
}

void GroupScreen::fillList() {
    ctx->posts->sortPosts(newest);
    list.clear();
    for (int i = 0; i < ctx->posts->getCount(); i++) {
        Post* post = ctx->posts->getAt(i);
        if (post->getGroupId() == groupId && !post->isHidden()) {
            list.add(post);
        }
    }
}

// each member row has Remove on the right and the owner also gets Mod to switch moderators
void GroupScreen::handleMemberClicks(float top) {
    StudyGroup* group = ctx->groups->findById(groupId);
    if (group == nullptr || !IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        return;
    }
    int myId = ctx->session->getCurrent()->getId();
    Vector2 mouse = GetMousePosition();
    if (mouse.y < Screen::TOP_BAR_HEIGHT) {
        return;
    }
    for (int i = 0; i < group->getMemberCount(); i++) {
        float y = top + 36 + i * MEMBER_ROW;
        int memberId = group->getMemberAt(i);
        Rectangle removeArea = {colX + colWidth - 90, y, 80, MEMBER_ROW};
        Rectangle modArea = {colX + colWidth - 160, y, 66, MEMBER_ROW};
        if (CheckCollisionPointRec(mouse, removeArea) && group->canRemove(myId, memberId)) {
            ctx->groups->removeMember(groupId, myId, memberId);
            return;
        }
        if (CheckCollisionPointRec(mouse, modArea) && group->getRole(myId) == ROLE_OWNER && memberId != myId) {
            ctx->groups->toggleModerator(groupId, myId, memberId);
            return;
        }
    }
}

void GroupScreen::postMessage() {
    int myId = ctx->session->getCurrent()->getId();
    StudyGroup* group = ctx->groups->findById(groupId);
    if (group == nullptr || !group->canPost(myId)) {
        return;
    }
    Post* post = PostFactory::createText(postBox.getText());
    if (post == nullptr) {
        ctx->toast->show("Write something first");
        return;
    }
    post->setBasics(ctx->posts->nextId(), myId, Time::now());
    post->setGroupId(groupId);
    ctx->posts->publishPost(post);
    postBox.clear();
}

void GroupScreen::update() {
    StudyGroup* group = ctx->groups->findById(groupId);
    if (group == nullptr) {
        // the group was deleted so there is nothing left to show
        ctx->screens->requestPop();
        return;
    }
    int myId = ctx->session->getCurrent()->getId();
    if (!group->isMember(myId)) {
        ctx->screens->requestPop();
        return;
    }
    float viewTop = Screen::TOP_BAR_HEIGHT;
    list.layout(colX, viewTop, colWidth, colHeight - viewTop - bottomInset);
    list.setHeaderHeight(getHeaderHeight());
    fillList();
    float top = list.getTop();
    float y = top + 36 + group->getMemberCount() * MEMBER_ROW + 8;
    if (canManage()) {
        addBox.setBounds(colX + 16, y, colWidth - 112, 44);
        addButton.setBounds(colX + colWidth - 86, y, 70, 44);
        y += 54;
    }
    postBox.setBounds(colX + 16, y, colWidth - 112, 44);
    postButton.setBounds(colX + colWidth - 86, y, 70, 44);
    leaveButton.setBounds(colX + 16, y + 54, colWidth - 32, 44);
    list.update();
    handleMemberClicks(top);
    if (canManage()) {
        addBox.update();
        addButton.update();
        if (addButton.wasClicked()) {
            Account* person = ctx->users->findByUsername(addBox.getText());
            if (person == nullptr || person->getTypeTag() == 5) {
                ctx->toast->show("No user with that username");
            } else if (ctx->groups->addMember(groupId, myId, person->getId())) {
                addBox.clear();
            } else {
                ctx->toast->show(ctx->groups->getLastError());
            }
        }
    }
    postBox.update();
    postButton.update();
    leaveButton.update();
    if (postButton.wasClicked()) {
        postMessage();
    }
    // the owner cannot leave because the group would have nobody in charge
    if (leaveButton.wasClicked()) {
        if (group->getRole(myId) == ROLE_OWNER) {
            ctx->toast->show("The owner cannot leave the group");
        } else {
            ctx->groups->leave(groupId, myId);
            ctx->screens->requestPop();
        }
    }
}

void GroupScreen::draw() const {
    drawBackground();
    StudyGroup* group = ctx->groups->findById(groupId);
    if (group == nullptr) {
        drawTopBar("Group");
        return;
    }
    int myId = ctx->session->getCurrent()->getId();
    float top = list.getTop();
    list.beginClip();
    drawLabel("Members (" + std::to_string(group->getMemberCount()) + ")", colX + 16, top + 8, 18, Theme::get().text());
    for (int i = 0; i < group->getMemberCount(); i++) {
        float y = top + 36 + i * MEMBER_ROW;
        Account* person = ctx->users->findById(group->getMemberAt(i));
        std::string name = "Unknown";
        if (person != nullptr) {
            name = person->getDisplayName();
        }
        int role = group->getRoleAt(i);
        std::string roleName = "";
        if (role == ROLE_OWNER) {
            roleName = "  (owner)";
        } else if (role == ROLE_MODERATOR) {
            roleName = "  (moderator)";
        }
        drawLabel(name + roleName, colX + 16, y + 9, 16, Theme::get().text());
        if (group->getRole(myId) == ROLE_OWNER && group->getMemberAt(i) != myId) {
            drawLabel("Mod", colX + colWidth - 150, y + 10, 15, Theme::get().link());
        }
        if (group->canRemove(myId, group->getMemberAt(i))) {
            drawLabel("Remove", colX + colWidth - 80, y + 10, 15, Theme::get().error());
        }
    }
    if (canManage()) {
        addBox.draw();
        addButton.draw();
    }
    postBox.draw();
    postButton.draw();
    leaveButton.draw();
    list.endClip();
    list.draw();
    drawTopBar(group->getName());
}
