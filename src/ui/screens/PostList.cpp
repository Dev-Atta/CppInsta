#include "ui/screens/PostList.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/ProfileScreen.h"
#include "ui/screens/PostDetailScreen.h"
#include "services/UserManager.h"
#include "services/PostManager.h"
#include "services/ImageStore.h"
#include "services/ActionManager.h"
#include "services/DeletePostAction.h"
#include "ui/screens/WordLinks.h"
#include "core/Session.h"

PostList::PostList(AppContext* context) {
    ctx = context;
    capacity = 8;
    count = 0;
    items = new Post*[capacity];
    headerHeight = 0;
    columnX = 0;
    columnWidth = 480;
}

PostList::~PostList() {
    delete[] items;
}

void PostList::grow() {
    capacity = capacity * 2;
    Post** bigger = new Post*[capacity];
    for (int i = 0; i < count; i++) {
        bigger[i] = items[i];
    }
    delete[] items;
    items = bigger;
}

void PostList::clear() {
    count = 0;
}

void PostList::add(Post* post) {
    if (count == capacity) {
        grow();
    }
    items[count] = post;
    count++;
}

int PostList::getCount() const {
    return count;
}

void PostList::setHeaderHeight(float height) {
    headerHeight = height;
}

void PostList::layout(float x, float y, float width, float height) {
    columnX = x;
    columnWidth = width;
    scroll.setBounds(x, y, width, height);
}

// where the content starts, which moves up as the list is scrolled
float PostList::getTop() const {
    return scroll.getBounds().y - scroll.getOffset();
}

void PostList::beginClip() const {
    scroll.begin();
}

void PostList::endClip() const {
    scroll.end();
}

DrawContext PostList::makeContext(const Post& post) const {
    Account* me = ctx->session->getCurrent();
    DrawContext drawContext;
    drawContext.x = columnX;
    drawContext.y = 0;
    drawContext.width = columnWidth;
    drawContext.viewerId = me->getId();
    drawContext.authorName = "Unknown";
    Account* author = ctx->users->findById(post.getAuthorId());
    if (author != nullptr) {
        drawContext.authorName = author->getDisplayName();
    }
    drawContext.textures = ctx->images;
    drawContext.canDelete = post.getAuthorId() == me->getId() || me->canDeleteAnyPost();
    drawContext.compact = false;
    return drawContext;
}

void PostList::update() {
    float total = headerHeight;
    for (int i = 0; i < count; i++) {
        total += items[i]->getHeight(makeContext(*items[i])) + 8;
    }
    scroll.setContentHeight(total);
    scroll.update();
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && scroll.isHovered()) {
        handleClick(GetMousePosition());
    }
}

// finds the post under the mouse then the part of it that was clicked
void PostList::handleClick(Vector2 mouse) {
    float y = getTop() + headerHeight;
    for (int i = 0; i < count; i++) {
        Post* post = items[i];
        DrawContext drawContext = makeContext(*post);
        float height = post->getHeight(drawContext);
        if (mouse.y < y || mouse.y >= y + height) {
            y += height + 8;
            continue;
        }
        int viewerId = drawContext.viewerId;
        // a tapped #tag or @name in the caption or the text body opens its screen
        std::string word = post->getCaptionWordAt(drawContext, y, mouse);
        if (word.empty()) {
            word = post->getBodyWordAt(drawContext, y + Post::HEADER_HEIGHT, mouse);
        }
        if (!word.empty() && WordLinks::open(ctx, word)) {
            return;
        }
        if (post->hitsDelete(drawContext, y, mouse)) {
            ctx->actions->start(new DeletePostAction(ctx->posts, post->getId()));
        } else if (post->hitsAuthor(drawContext, y, mouse)) {
            Account* author = ctx->users->findById(post->getAuthorId());
            if (author != nullptr) {
                ctx->screens->push(new ProfileScreen(ctx, author, true));
            }
        } else if (post->hitsComments(drawContext, y, mouse)) {
            ctx->screens->push(new PostDetailScreen(ctx, post->getId()));
        } else if (post->hitsHeart(drawContext, y, mouse)) {
            ctx->posts->likePost(post->getId(), viewerId);
        } else if (post->click(drawContext, y, mouse)) {
            ctx->posts->save();
        }
        return;
    }
}

void PostList::draw() const {
    scroll.begin();
    float y = getTop() + headerHeight;
    float viewBottom = scroll.getBounds().y + scroll.getBounds().height;
    for (int i = 0; i < count; i++) {
        DrawContext drawContext = makeContext(*items[i]);
        float height = items[i]->getHeight(drawContext);
        // posts outside the view are skipped
        if (y + height > 0 && y < viewBottom) {
            items[i]->draw(drawContext, y);
        }
        y += height + 8;
    }
    scroll.end();
    scroll.draw();
}
