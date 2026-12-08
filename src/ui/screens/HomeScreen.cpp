#include "ui/screens/HomeScreen.h"
#include "services/PostManager.h"
#include "services/UserManager.h"
#include "services/SocialGraph.h"
#include "services/VisibilityRule.h"
#include "services/PinnedFirst.h"
#include "core/Session.h"

HomeScreen::HomeScreen(AppContext* context) : Screen(context, false),
    list(context),
    newestButton("Newest", true),
    topButton("Top", false),
    emptyLabel("Follow people to fill your feed", 16, LABEL_MUTED) {
    byLikes = false;
    emptyLabel.setCentered(true);
}

// the feed holds your own posts, posts of people you follow and notices
void HomeScreen::fillList() {
    int myId = ctx->session->getCurrent()->getId();
    if (byLikes) {
        ctx->posts->sortPosts(PinnedFirst(mostLiked));
    } else {
        ctx->posts->sortPosts(PinnedFirst(newest));
    }
    list.clear();
    for (int i = 0; i < ctx->posts->getCount(); i++) {
        Post* post = ctx->posts->getAt(i);
        int authorId = post->getAuthorId();
        if (post->isHidden() || !ctx->visibility->canSeePost(*post, myId)) {
            continue;
        }
        bool mine = authorId == myId;
        bool followed = ctx->graph->isFollowing(myId, authorId) && !ctx->graph->isMuted(myId, authorId);
        if (mine || followed || post->isPinned()) {
            list.add(post);
        }
    }
}

void HomeScreen::update() {
    float viewTop = Screen::TOP_BAR_HEIGHT;
    list.layout(colX, viewTop, colWidth, colHeight - viewTop - bottomInset);
    newestButton.setBounds(colX + colWidth - 170, 9, 76, 32);
    topButton.setBounds(colX + colWidth - 86, 9, 70, 32);
    emptyLabel.setBounds(colX + 16, viewTop + 80, colWidth - 32, 16);
    newestButton.update();
    topButton.update();
    if (newestButton.wasClicked()) {
        byLikes = false;
    }
    if (topButton.wasClicked()) {
        byLikes = true;
    }
    newestButton.setPrimary(!byLikes);
    topButton.setPrimary(byLikes);
    fillList();
    list.update();
}

void HomeScreen::draw() const {
    drawBackground();
    if (list.getCount() == 0) {
        emptyLabel.draw();
    }
    list.draw();
    drawTopBar("FASTgram");
    newestButton.draw();
    topButton.draw();
}
