#include "ui/screens/ProfileScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/LoginScreen.h"
#include "ui/screens/PeopleListScreen.h"
#include "ui/screens/SettingsScreen.h"
#include "ui/screens/EditProfileScreen.h"
#include "ui/screens/ChatScreen.h"
#include "services/ChatManager.h"
#include "services/BadgeCollection.h"
#include "services/UserManager.h"
#include "services/PostManager.h"
#include "services/SocialGraph.h"
#include "services/VisibilityRule.h"
#include "core/Session.h"
#include "core/Theme.h"
#include "core/DrawHelper.h"

ProfileScreen::ProfileScreen(AppContext* context, Account* account, bool showBack) : Screen(context, showBack),
    owner(account),
    list(context),
    followButton("Follow", true),
    blockButton("Block", false),
    muteButton("Mute", false),
    restrictButton("Restrict", false),
    privateButton("", false),
    editButton("Edit profile", false),
    settingsButton("Settings", true),
    messageButton("Message", false),
    joinButton("Join", true) {
}

bool ProfileScreen::isMe() const {
    return owner->getId() == ctx->session->getCurrent()->getId();
}

bool ProfileScreen::isBlockedPair() const {
    return ctx->graph->isBlocked(owner->getId(), ctx->session->getCurrent()->getId());
}

// always asks the one visibility rule
bool ProfileScreen::canSeeContent() const {
    return ctx->visibility->canSee(*owner, ctx->session->getCurrent()->getId());
}

// the names of the badges this account has earned
std::string ProfileScreen::getBadgeText() const {
    UserStats stats = {ctx->posts->countByAuthor(owner->getId()), owner->getStreak()};
    std::string text = "";
    for (int i = 0; i < ctx->badges->getCount(); i++) {
        if (ctx->badges->getAt(i)->isEarned(stats)) {
            if (!text.empty()) {
                text += ", ";
            }
            text += ctx->badges->getAt(i)->getName();
        }
    }
    if (text.empty()) {
        return "No badges yet";
    }
    return "Badges: " + text;
}

float ProfileScreen::getBioHeight() const {
    if (owner->getBio().empty() || !canSeeContent()) {
        return 0;
    }
    return measureWrapped(owner->getBio(), colWidth - 32, 15) + 8;
}

float ProfileScreen::getHeaderHeight() const {
    float height = 192 + getBioHeight();
    if (isMe()) {
        return height + 110;
    }
    if (isBlockedPair() && !ctx->graph->hasBlocked(ctx->session->getCurrent()->getId(), owner->getId())) {
        return height;
    }
    if (!canSeeContent()) {
        height += 40;
    }
    height += 110;
    // the message and join row
    if (!ctx->graph->hasBlocked(ctx->session->getCurrent()->getId(), owner->getId())) {
        height += 54;
    }
    return height;
}

void ProfileScreen::layoutButtons(float top) {
    float x = colX + 16;
    float width = colWidth - 32;
    float y = top + 192 + getBioHeight();
    privateButton.setBounds(x, y, width, 44);
    editButton.setBounds(x, y + 54, (width - 10) / 2, 44);
    settingsButton.setBounds(x + (width - 10) / 2 + 10, y + 54, (width - 10) / 2, 44);
    // a society also has a Join button next to Message
    if (owner->supportsMembers()) {
        messageButton.setBounds(x, y + 108, (width - 10) / 2, 44);
        joinButton.setBounds(x + (width - 10) / 2 + 10, y + 108, (width - 10) / 2, 44);
    } else {
        messageButton.setBounds(x, y + 108, width, 44);
    }
    followButton.setBounds(x, y, width, 44);
    float third = (width - 20) / 3;
    blockButton.setBounds(x, y + 54, third, 44);
    muteButton.setBounds(x + third + 10, y + 54, third, 44);
    restrictButton.setBounds(x + 2 * (third + 10), y + 54, third, 44);
}

void ProfileScreen::updateTexts() {
    int me = ctx->session->getCurrent()->getId();
    int other = owner->getId();
    if (isMe()) {
        if (owner->isPrivate()) {
            privateButton.setText("Account is private (tap to make public)");
        } else {
            privateButton.setText("Account is public (tap to make private)");
        }
        return;
    }
    if (ctx->graph->isFollowing(me, other)) {
        followButton.setText("Unfollow");
        followButton.setPrimary(false);
    } else if (ctx->graph->hasRequested(me, other)) {
        followButton.setText("Requested (tap to cancel)");
        followButton.setPrimary(false);
    } else {
        if (owner->isPrivate()) {
            followButton.setText("Request to follow");
        } else {
            followButton.setText("Follow");
        }
        followButton.setPrimary(true);
    }
    if (owner->isMember(me)) {
        joinButton.setText("Leave society");
        joinButton.setPrimary(false);
    } else {
        joinButton.setText("Join society");
        joinButton.setPrimary(true);
    }
    if (ctx->graph->hasBlocked(me, other)) {
        blockButton.setText("Unblock");
    } else {
        blockButton.setText("Block");
    }
    if (ctx->graph->isMuted(me, other)) {
        muteButton.setText("Unmute");
    } else {
        muteButton.setText("Mute");
    }
    if (ctx->graph->isRestricted(me, other)) {
        restrictButton.setText("Unrestrict");
    } else {
        restrictButton.setText("Restrict");
    }
}

void ProfileScreen::updateButtons() {
    int me = ctx->session->getCurrent()->getId();
    int other = owner->getId();
    if (isMe()) {
        privateButton.update();
        editButton.update();
        settingsButton.update();
        if (privateButton.wasClicked()) {
            owner->setPrivate(!owner->isPrivate());
            if (!owner->isPrivate()) {
                ctx->graph->acceptAllFor(me);
            }
            ctx->users->save();
        }
        if (editButton.wasClicked()) {
            ctx->screens->push(new EditProfileScreen(ctx));
        }
        if (settingsButton.wasClicked()) {
            ctx->screens->push(new SettingsScreen(ctx));
        }
        return;
    }
    bool iBlocked = ctx->graph->hasBlocked(me, other);
    if (isBlockedPair() && !iBlocked) {
        return;
    }
    blockButton.update();
    if (!iBlocked) {
        messageButton.update();
        if (owner->supportsMembers()) {
            joinButton.update();
        }
        followButton.update();
        muteButton.update();
        restrictButton.update();
    }
    if (followButton.wasClicked() && !iBlocked) {
        if (ctx->graph->isFollowing(me, other) || ctx->graph->hasRequested(me, other)) {
            ctx->graph->unfollow(me, other);
        } else {
            ctx->graph->follow(me, other, owner->isPrivate());
        }
    }
    if (messageButton.wasClicked() && !iBlocked) {
        Chat* chat = ctx->chats->getOrCreate(me, other);
        ctx->screens->push(new ChatScreen(ctx, chat->getId()));
        return;
    }
    if (joinButton.wasClicked() && !iBlocked && owner->supportsMembers()) {
        if (owner->isMember(me)) {
            owner->leave(me);
        } else {
            owner->join(me);
        }
        ctx->users->save();
    }
    if (blockButton.wasClicked()) {
        if (iBlocked) {
            ctx->graph->unblock(me, other);
        } else {
            ctx->graph->block(me, other);
        }
    }
    if (muteButton.wasClicked() && !iBlocked) {
        ctx->graph->toggleMute(me, other);
    }
    if (restrictButton.wasClicked() && !iBlocked) {
        ctx->graph->toggleRestrict(me, other);
    }
}

void ProfileScreen::update() {
    float viewTop = Screen::TOP_BAR_HEIGHT;
    list.layout(colX, viewTop, colWidth, colHeight - viewTop - bottomInset);
    list.setHeaderHeight(getHeaderHeight());
    list.clear();
    if (canSeeContent()) {
        int me = ctx->session->getCurrent()->getId();
        ctx->posts->sortPosts(newest);
        for (int i = 0; i < ctx->posts->getCount(); i++) {
            Post* post = ctx->posts->getAt(i);
            if (post->getAuthorId() == owner->getId() && !post->isHidden() && ctx->visibility->canSeePost(*post, me)) {
                list.add(post);
            }
        }
    }
    float top = list.getTop();
    layoutButtons(top);
    updateTexts();
    list.update();

    // the counts open the followers and following lists
    if (canSeeContent() && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        Vector2 mouse = GetMousePosition();
        Rectangle followersArea = {colX + 220, top + 30, 110, 60};
        Rectangle followingArea = {colX + 330, top + 30, 110, 60};
        if (CheckCollisionPointRec(mouse, followersArea) && mouse.y > viewTop) {
            ctx->screens->push(new PeopleListScreen(ctx, owner, PEOPLE_FOLLOWERS));
            return;
        }
        if (CheckCollisionPointRec(mouse, followingArea) && mouse.y > viewTop) {
            ctx->screens->push(new PeopleListScreen(ctx, owner, PEOPLE_FOLLOWING));
            return;
        }
    }
    updateButtons();
}

void ProfileScreen::draw() const {
    drawBackground();
    float top = list.getTop();
    list.beginClip();
    drawAvatar(colX + 56, top + 56, 36, owner->getDisplayName(), owner->getId());
    drawLabel(owner->getDisplayName(), colX + 16, top + 104, 20, Theme::get().text());
    std::string kindLine = "@" + owner->getUsername() + "  -  " + owner->getTypeName();
    if (owner->supportsMembers()) {
        kindLine += "  -  " + std::to_string(owner->getMemberCount()) + " member";
        if (owner->getMemberCount() != 1) {
            kindLine += "s";
        }
    }
    drawLabel(kindLine, colX + 16, top + 132, 14, Theme::get().secondaryText());
    bool visible = canSeeContent();
    if (visible) {
        std::string numbers[3] = {std::to_string(ctx->posts->countByAuthor(owner->getId())), std::to_string(ctx->graph->followerCount(owner->getId())), std::to_string(ctx->graph->followingCount(owner->getId()))};
        const char* names[3] = {"posts", "followers", "following"};
        for (int i = 0; i < 3; i++) {
            float left = colX + 110 + i * 110;
            drawLabel(numbers[i], left + (110 - measureLabel(numbers[i], 22)) / 2, top + 36, 22, Theme::get().text());
            drawLabel(names[i], left + (110 - measureLabel(names[i], 13)) / 2, top + 64, 13, Theme::get().secondaryText());
        }
        drawLabel(getBadgeText(), colX + 16, top + 156, 13, Theme::get().link());
        if (!owner->getBio().empty()) {
            drawWrapped(owner->getBio(), colX + 16, top + 180, colWidth - 32, 15, Theme::get().text());
        }
    }
    int me = ctx->session->getCurrent()->getId();
    if (isMe()) {
        privateButton.draw();
        editButton.draw();
        settingsButton.draw();
    } else if (isBlockedPair() && !ctx->graph->hasBlocked(me, owner->getId())) {
        drawLabel("This account is not available", colX + 16, top + 164, 16, Theme::get().secondaryText());
    } else {
        blockButton.draw();
        if (!ctx->graph->hasBlocked(me, owner->getId())) {
            followButton.draw();
            muteButton.draw();
            restrictButton.draw();
            messageButton.draw();
            if (owner->supportsMembers()) {
                joinButton.draw();
            }
        }
    }
    if (!visible && !isBlockedPair()) {
        drawLabel("This account is private. Follow to see posts.", colX + 16, top + 360 + getBioHeight(), 15, Theme::get().secondaryText());
    }
    list.endClip();
    list.draw();
    std::string title = "@" + owner->getUsername();
    drawTopBar(title);
}
