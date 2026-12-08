#include "ui/screens/PostDetailScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/ProfileScreen.h"
#include "services/UserManager.h"
#include "services/PostManager.h"
#include "services/ImageStore.h"
#include "services/SocialGraph.h"
#include "services/ActionManager.h"
#include "services/DeletePostAction.h"
#include "core/Session.h"
#include "core/DrawHelper.h"
#include "core/Theme.h"

const float INPUT_HEIGHT = 60;
const float INDENT = 24;

PostDetailScreen::PostDetailScreen(AppContext* context, int id) : Screen(context, true),
    replyBox("Add a comment...", Comment::MAX_TEXT, false),
    editBox("", 200, false),
    sendButton("Send", true),
    cancelReplyButton("Cancel", false),
    editButton("Edit", false),
    saveButton("Save", true),
    cancelEditButton("Cancel", false) {
    postId = id;
    replyTo = 0;
    editing = false;
    baseY = 0;
    editRowY = 0;
    commentsY = 0;
}

Post* PostDetailScreen::getPost() const {
    return ctx->posts->findById(postId);
}

bool PostDetailScreen::isMyPost(const Post& post) const {
    return post.getAuthorId() == ctx->session->getCurrent()->getId();
}

DrawContext PostDetailScreen::makeContext(const Post& post) const {
    Account* me = ctx->session->getCurrent();
    DrawContext drawContext;
    drawContext.x = colX;
    drawContext.y = 0;
    drawContext.width = colWidth;
    drawContext.viewerId = me->getId();
    drawContext.authorName = "Unknown";
    Account* author = ctx->users->findById(post.getAuthorId());
    if (author != nullptr) {
        drawContext.authorName = author->getDisplayName();
    }
    drawContext.textures = ctx->images;
    drawContext.canDelete = isMyPost(post) || me->canDeleteAnyPost();
    drawContext.compact = false;
    return drawContext;
}

// blocked people are hidden and so are comments of restricted people (except for the writer and the post owner)
bool PostDetailScreen::commentVisible(const Comment& comment, const Post& post) const {
    int me = ctx->session->getCurrent()->getId();
    if (comment.getAuthorId() == me) {
        return true;
    }
    if (ctx->graph->isBlocked(me, comment.getAuthorId())) {
        return false;
    }
    bool restricted = ctx->graph->isRestricted(post.getAuthorId(), comment.getAuthorId());
    return !restricted || post.getAuthorId() == me;
}

float PostDetailScreen::commentTextHeight(const Comment& comment, int depth) const {
    return measureWrapped(comment.getText(), colWidth - 32 - depth * INDENT - 28, 15);
}

float PostDetailScreen::commentHeight(const Comment& comment, const Post& post, int depth) const {
    if (!commentVisible(comment, post)) {
        return 0;
    }
    float height = 32 + commentTextHeight(comment, depth) + 4 + 24 + 8;
    if (!comment.isCollapsed()) {
        for (int i = 0; i < comment.getReplyCount(); i++) {
            height += commentHeight(*comment.getReply(i), post, depth + 1);
        }
    }
    return height;
}

void PostDetailScreen::layout(const Post& post) {
    float viewTop = Screen::TOP_BAR_HEIGHT;
    scroll.setBounds(colX, viewTop, colWidth, colHeight - viewTop - INPUT_HEIGHT);
    baseY = viewTop - scroll.getOffset();
    DrawContext drawContext = makeContext(post);
    float y = baseY + post.getHeight(drawContext) + 8;
    editRowY = y;
    if (isMyPost(post)) {
        y += 52;
    }
    commentsY = y + 30;
    float total = commentsY - baseY;
    for (int i = 0; i < post.getTopCommentCount(); i++) {
        total += commentHeight(*post.getTopComment(i), post, 0);
    }
    scroll.setContentHeight(total + 20);

    float left = colX + 16;
    editButton.setBounds(left, editRowY, 90, 38);
    editBox.setBounds(left, editRowY, colWidth - 32 - 164, 44);
    saveButton.setBounds(colX + colWidth - 16 - 154, editRowY, 74, 44);
    cancelEditButton.setBounds(colX + colWidth - 16 - 74, editRowY, 74, 44);

    float inputY = colHeight - INPUT_HEIGHT + 8;
    float boxWidth = colWidth - 24 - 78;
    if (replyTo != 0) {
        boxWidth -= 78;
    }
    replyBox.setBounds(colX + 12, inputY, boxWidth, 44);
    sendButton.setBounds(colX + 12 + boxWidth + 8, inputY, 70, 44);
    cancelReplyButton.setBounds(colX + 12 + boxWidth + 8 + 78, inputY, 70, 44);
}

float PostDetailScreen::drawComment(const Comment& comment, const Post& post, int depth, float y) const {
    if (!commentVisible(comment, post)) {
        return 0;
    }
    int me = ctx->session->getCurrent()->getId();
    float x = colX + 16 + depth * INDENT;
    float textHeight = commentTextHeight(comment, depth);
    float rowHeight = 32 + textHeight + 4 + 24 + 8;
    std::string name = "Unknown";
    Account* author = ctx->users->findById(comment.getAuthorId());
    if (author != nullptr) {
        name = author->getDisplayName();
    }
    if (depth > 0) {
        DrawRectangleRec(Rectangle{x - 8, y, 2, rowHeight}, Theme::get().border());
    }
    drawAvatar(x + 10, y + 18, 10, name, comment.getAuthorId());
    drawLabel(name, x + 28, y + 10, 15, Theme::get().text());
    drawLabel(comment.getCreatedAt().toLabel(), x + 28 + measureLabel(name, 15) + 10, y + 13, 12, Theme::get().secondaryText());
    drawWrapped(comment.getText(), x + 28, y + 32, colWidth - 32 - depth * INDENT - 28, 15, Theme::get().text());

    float actionsY = y + 32 + textHeight + 4;
    Color heartColor = Theme::get().secondaryText();
    if (comment.isLikedBy(me)) {
        heartColor = Theme::get().error();
    }
    drawHeart(x + 28, actionsY + 4, 16, heartColor);
    drawLabel(std::to_string(comment.getLikeCount()), x + 50, actionsY + 4, 14, Theme::get().text());
    if (depth < MAX_DEPTH) {
        drawLabel("Reply", x + 92, actionsY + 4, 14, Theme::get().link());
    }
    if (comment.getAuthorId() == me || ctx->session->getCurrent()->canDeleteAnyPost()) {
        drawLabel("Delete", x + 148, actionsY + 4, 14, Theme::get().error());
    }
    if (comment.getReplyCount() > 0) {
        std::string label = "Hide replies";
        if (comment.isCollapsed()) {
            label = "Show replies (" + std::to_string(comment.getReplyCount()) + ")";
        }
        drawLabel(label, x + 214, actionsY + 4, 14, Theme::get().secondaryText());
    }
    float used = rowHeight;
    if (!comment.isCollapsed()) {
        for (int i = 0; i < comment.getReplyCount(); i++) {
            used += drawComment(*comment.getReply(i), post, depth + 1, y + used);
        }
    }
    return used;
}

// goes through the comments in the same order as drawing and acts on the one that was clicked
bool PostDetailScreen::clickComment(Comment& comment, const Post& post, int depth, float& y, Vector2 mouse) {
    if (!commentVisible(comment, post)) {
        return false;
    }
    int me = ctx->session->getCurrent()->getId();
    float x = colX + 16 + depth * INDENT;
    float rowTop = y;
    float actionsY = rowTop + 32 + commentTextHeight(comment, depth) + 4;
    y += 32 + commentTextHeight(comment, depth) + 4 + 24 + 8;
    Rectangle heartArea = {x + 24, actionsY, 60, 24};
    Rectangle replyArea = {x + 88, actionsY, 52, 24};
    Rectangle deleteArea = {x + 144, actionsY, 62, 24};
    Rectangle collapseArea = {x + 210, actionsY, 150, 24};
    if (CheckCollisionPointRec(mouse, heartArea)) {
        ctx->posts->toggleCommentLike(postId, comment.getId(), me);
        return true;
    }
    if (depth < MAX_DEPTH && CheckCollisionPointRec(mouse, replyArea)) {
        replyTo = comment.getId();
        Account* author = ctx->users->findById(comment.getAuthorId());
        replyName = "";
        if (author != nullptr) {
            replyName = author->getDisplayName();
        }
        replyBox.setPlaceholder("Reply to " + replyName + "...");
        replyBox.setFocused(true);
        return true;
    }
    if (CheckCollisionPointRec(mouse, deleteArea) && (comment.getAuthorId() == me || ctx->session->getCurrent()->canDeleteAnyPost())) {
        if (replyTo == comment.getId()) {
            replyTo = 0;
        }
        ctx->posts->deleteComment(postId, comment.getId());
        return true;
    }
    if (comment.getReplyCount() > 0 && CheckCollisionPointRec(mouse, collapseArea)) {
        comment.toggleCollapsed();
        return true;
    }
    if (!comment.isCollapsed()) {
        for (int i = 0; i < comment.getReplyCount(); i++) {
            if (clickComment(*comment.getReply(i), post, depth + 1, y, mouse)) {
                return true;
            }
        }
    }
    return false;
}

void PostDetailScreen::clickPost(Post& post, Vector2 mouse) {
    DrawContext drawContext = makeContext(post);
    float height = post.getHeight(drawContext);
    if (mouse.y < baseY || mouse.y >= baseY + height) {
        return;
    }
    if (post.hitsDelete(drawContext, baseY, mouse)) {
        ctx->actions->start(new DeletePostAction(ctx->posts, post.getId()));
        ctx->screens->requestPop();
    } else if (post.hitsAuthor(drawContext, baseY, mouse)) {
        Account* author = ctx->users->findById(post.getAuthorId());
        if (author != nullptr) {
            ctx->screens->push(new ProfileScreen(ctx, author, true));
        }
    } else if (post.hitsComments(drawContext, baseY, mouse)) {
        replyTo = 0;
        replyBox.setPlaceholder("Add a comment...");
        replyBox.setFocused(true);
    } else if (post.hitsHeart(drawContext, baseY, mouse)) {
        ctx->posts->likePost(post.getId(), drawContext.viewerId);
    } else if (post.click(drawContext, baseY, mouse)) {
        ctx->posts->save();
    }
}

void PostDetailScreen::sendComment() {
    if (replyBox.getText().empty()) {
        return;
    }
    ctx->posts->addComment(postId, replyTo, ctx->session->getCurrent()->getId(), replyBox.getText());
    replyBox.clear();
    replyTo = 0;
    replyBox.setPlaceholder("Add a comment...");
}

void PostDetailScreen::update() {
    Post* post = getPost();
    // the post can disappear while the screen is open
    if (post == nullptr || post->isHidden()) {
        ctx->screens->requestPop();
        return;
    }
    layout(*post);
    scroll.update();
    replyBox.update();
    sendButton.update();
    if (replyTo != 0) {
        cancelReplyButton.update();
        if (cancelReplyButton.wasClicked()) {
            replyTo = 0;
            replyBox.setPlaceholder("Add a comment...");
        }
    }
    if (sendButton.wasClicked() || (replyBox.isFocused() && IsKeyPressed(KEY_ENTER))) {
        sendComment();
    }

    if (isMyPost(*post)) {
        if (editing) {
            editBox.update();
            saveButton.update();
            cancelEditButton.update();
            if (saveButton.wasClicked()) {
                if (post->setEditableText(editBox.getText())) {
                    ctx->posts->save();
                    editing = false;
                    message = "";
                } else {
                    message = "That text is not allowed";
                }
            }
            if (cancelEditButton.wasClicked()) {
                editing = false;
                message = "";
            }
        } else {
            editButton.update();
            if (editButton.wasClicked()) {
                editing = true;
                editBox.setText(post->getEditableText());
                editBox.setFocused(true);
            }
        }
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && scroll.isHovered()) {
        Vector2 mouse = GetMousePosition();
        clickPost(*post, mouse);
        float y = commentsY;
        for (int i = 0; i < post->getTopCommentCount(); i++) {
            if (clickComment(*post->getTopComment(i), *post, 0, y, mouse)) {
                break;
            }
        }
    }
}

void PostDetailScreen::draw() const {
    drawBackground();
    Post* post = getPost();
    if (post == nullptr) {
        drawTopBar("Post");
        return;
    }
    scroll.begin();
    post->draw(makeContext(*post), baseY);
    if (isMyPost(*post)) {
        if (editing) {
            editBox.draw();
            saveButton.draw();
            cancelEditButton.draw();
        } else {
            editButton.draw();
        }
    }
    drawLabel("Comments (" + std::to_string(post->getCommentCount()) + ")", colX + 16, commentsY - 24, 16, Theme::get().secondaryText());
    if (!message.empty()) {
        drawLabel(message, colX + 200, commentsY - 24, 14, Theme::get().error());
    }
    float y = commentsY;
    for (int i = 0; i < post->getTopCommentCount(); i++) {
        y += drawComment(*post->getTopComment(i), *post, 0, y);
    }
    scroll.end();
    scroll.draw();

    DrawRectangleRec(Rectangle{colX, colHeight - INPUT_HEIGHT, colWidth, INPUT_HEIGHT}, Theme::get().card());
    DrawRectangleRec(Rectangle{colX, colHeight - INPUT_HEIGHT, colWidth, 1}, Theme::get().border());
    replyBox.draw();
    sendButton.draw();
    if (replyTo != 0) {
        cancelReplyButton.draw();
    }
    drawTopBar("Post");
}
