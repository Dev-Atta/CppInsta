#include "models/Post.h"
#include "core/BinaryIO.h"
#include "core/DrawHelper.h"
#include "core/Theme.h"

Post::Post() {
    id = 0;
    authorId = 0;
    hidden = false;
    groupId = 0;
    commentCapacity = 4;
    topCommentCount = 0;
    comments = new Comment*[commentCapacity];
}

Post::~Post() {
    for (int i = 0; i < topCommentCount; i++) {
        delete comments[i];
    }
    delete[] comments;
}

void Post::growComments() {
    commentCapacity = commentCapacity * 2;
    Comment** bigger = new Comment*[commentCapacity];
    for (int i = 0; i < topCommentCount; i++) {
        bigger[i] = comments[i];
    }
    delete[] comments;
    comments = bigger;
}

void Post::setBasics(int newId, int newAuthorId, Time created) {
    id = newId;
    authorId = newAuthorId;
    createdAt = created;
}

bool Post::setCaption(const std::string& text) {
    if (text.size() > MAX_CAPTION) {
        return false;
    }
    caption = text;
    return true;
}

int Post::getId() const {
    return id;
}

int Post::getAuthorId() const {
    return authorId;
}

const std::string& Post::getCaption() const {
    return caption;
}

Time Post::getCreatedAt() const {
    return createdAt;
}

int Post::getLikeCount() const {
    return likes.getLikeCount();
}

bool Post::isLikedBy(int userId) const {
    return likes.isLikedBy(userId);
}

bool Post::toggleLike(int userId) {
    return likes.toggle(userId);
}

bool Post::isHidden() const {
    return hidden;
}

void Post::setHidden(bool value) {
    hidden = value;
}

// ab comment is post ki ownership mein hai
bool Post::addComment(Comment* comment) {
    if (comment == nullptr) {
        return false;
    }
    if (topCommentCount == commentCapacity) {
        growComments();
    }
    comments[topCommentCount] = comment;
    topCommentCount++;
    return true;
}

bool Post::removeComment(int commentId) {
    for (int i = 0; i < topCommentCount; i++) {
        if (comments[i]->getId() == commentId) {
            delete comments[i];
            for (int j = i; j < topCommentCount - 1; j++) {
                comments[j] = comments[j + 1];
            }
            topCommentCount--;
            return true;
        }
        if (comments[i]->removeReply(commentId)) {
            return true;
        }
    }
    return false;
}

Comment* Post::findComment(int commentId) {
    for (int i = 0; i < topCommentCount; i++) {
        Comment* found = comments[i]->find(commentId);
        if (found != nullptr) {
            return found;
        }
    }
    return nullptr;
}

int Post::getTopCommentCount() const {
    return topCommentCount;
}

Comment* Post::getTopComment(int index) const {
    if (index < 0 || index >= topCommentCount) {
        return nullptr;
    }
    return comments[index];
}

// counts replies too
int Post::getCommentCount() const {
    int total = 0;
    for (int i = 0; i < topCommentCount; i++) {
        total += comments[i]->countAll();
    }
    return total;
}

int Post::maxCommentId() const {
    int biggest = 0;
    for (int i = 0; i < topCommentCount; i++) {
        int other = comments[i]->maxId();
        if (other > biggest) {
            biggest = other;
        }
    }
    return biggest;
}

bool Post::onClick(const DrawContext& ctx, float y, Vector2 mouse) {
    return false;
}

int Post::getGroupId() const {
    return groupId;
}

void Post::setGroupId(int newGroupId) {
    groupId = newGroupId;
}

void Post::purgeUser(int userId) {
    likes.removeUser(userId);
    int i = 0;
    while (i < topCommentCount) {
        if (comments[i]->getAuthorId() == userId) {
            delete comments[i];
            for (int j = i; j < topCommentCount - 1; j++) {
                comments[j] = comments[j + 1];
            }
            topCommentCount--;
        } else {
            comments[i]->purgeUser(userId);
            i++;
        }
    }
}

std::string Post::getCaptionWordAt(const DrawContext& ctx, float y, Vector2 mouse) const {
    float footerY = y + HEADER_HEIGHT + getBodyHeight(ctx.width);
    return findWordAt(caption, ctx.x + 12, footerY + 44, ctx.width - 24, 16, mouse);
}

std::string Post::getBodyWordAt(const DrawContext& ctx, float y, Vector2 mouse) const {
    return "";
}

bool Post::isPinned() const {
    return false;
}

std::string Post::getEditableText() const {
    return caption;
}

bool Post::setEditableText(const std::string& text) {
    return setCaption(text);
}

int Post::getImageCount() const {
    return 0;
}

const std::string& Post::getImageAt(int index) const {
    static const std::string none = "";
    return none;
}

// like wali row aur us ke neeche caption
float Post::getFooterHeight(float width) const {
    float height = 44;
    if (!caption.empty()) {
        height += measureWrapped(caption, width - 24, 16) + 8;
    }
    return height + 8;
}

float Post::getHeight(const DrawContext& ctx) const {
    if (ctx.compact) {
        return getBodyHeight(ctx.width);
    }
    return HEADER_HEIGHT + getBodyHeight(ctx.width) + getFooterHeight(ctx.width);
}

float Post::draw(const DrawContext& ctx, float y) const {
    if (ctx.compact) {
        drawBody(ctx, y);
        return getBodyHeight(ctx.width);
    }
    float height = getHeight(ctx);
    DrawRectangleRec(Rectangle{ctx.x, y, ctx.width, height}, Theme::get().card());
    DrawRectangleRec(Rectangle{ctx.x, y + height - 1, ctx.width, 1}, Theme::get().border());

    drawAvatar(ctx.x + 30, y + 28, 16, ctx.authorName, authorId);
    drawLabel(ctx.authorName, ctx.x + 54, y + 10, 17, Theme::get().text());
    drawLabel(createdAt.toLabel(), ctx.x + 54, y + 32, 13, Theme::get().secondaryText());
    if (ctx.canDelete) {
        drawLabel("Delete", ctx.x + ctx.width - 70, y + 20, 15, Theme::get().error());
    }

    float bodyY = y + HEADER_HEIGHT;
    drawBody(ctx, bodyY);

    float footerY = bodyY + getBodyHeight(ctx.width);
    Color heartColor = Theme::get().secondaryText();
    if (likes.isLikedBy(ctx.viewerId)) {
        heartColor = Theme::get().error();
    }
    drawHeart(ctx.x + 12, footerY + 10, 24, heartColor);
    drawLabel(std::to_string(likes.getLikeCount()), ctx.x + 46, footerY + 12, 17, Theme::get().text());
    std::string commentText = std::to_string(getCommentCount()) + " comments";
    if (getCommentCount() == 1) {
        commentText = "1 comment";
    }
    drawLabel(commentText, ctx.x + ctx.width - 12 - measureLabel(commentText, 15), footerY + 14, 15, Theme::get().link());
    if (!caption.empty()) {
        drawRichText(caption, ctx.x + 12, footerY + 44, ctx.width - 24, 16, Theme::get().text());
    }
    return height;
}

bool Post::hitsHeart(const DrawContext& ctx, float y, Vector2 mouse) const {
    float footerY = y + HEADER_HEIGHT + getBodyHeight(ctx.width);
    return CheckCollisionPointRec(mouse, Rectangle{ctx.x, footerY, 100, 44});
}

bool Post::hitsAuthor(const DrawContext& ctx, float y, Vector2 mouse) const {
    return CheckCollisionPointRec(mouse, Rectangle{ctx.x, y, ctx.width - 90, HEADER_HEIGHT});
}

bool Post::hitsComments(const DrawContext& ctx, float y, Vector2 mouse) const {
    float footerY = y + HEADER_HEIGHT + getBodyHeight(ctx.width);
    return CheckCollisionPointRec(mouse, Rectangle{ctx.x + ctx.width - 150, footerY, 150, 44});
}

bool Post::hitsDelete(const DrawContext& ctx, float y, Vector2 mouse) const {
    if (!ctx.canDelete) {
        return false;
    }
    return CheckCollisionPointRec(mouse, Rectangle{ctx.x + ctx.width - 90, y, 90, HEADER_HEIGHT});
}

// only the body reacts here because the other parts have their own hit functions
bool Post::click(const DrawContext& ctx, float y, Vector2 mouse) {
    float bodyY = y + HEADER_HEIGHT;
    Rectangle bodyArea = {ctx.x, bodyY, ctx.width, getBodyHeight(ctx.width)};
    if (CheckCollisionPointRec(mouse, bodyArea)) {
        return onClick(ctx, bodyY, mouse);
    }
    return false;
}

void Post::write(std::ostream& out) const {
    writeInt(out, id);
    writeInt(out, authorId);
    writeString(out, caption);
    writeLong(out, createdAt.getSeconds());
    likes.write(out);
    writeInt(out, groupId);
}

bool Post::read(std::istream& in) {
    long seconds = 0;
    if (!readInt(in, id) || !readInt(in, authorId) || !readString(in, caption) || !readLong(in, seconds)) {
        return false;
    }
    createdAt = Time(seconds);
    return likes.read(in) && readInt(in, groupId);
}
