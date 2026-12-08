#include "models/NoticePost.h"
#include "core/BinaryIO.h"
#include "core/DrawHelper.h"
#include "core/Theme.h"

bool NoticePost::setTitle(const std::string& newTitle) {
    if (newTitle.empty() || newTitle.size() > 50) {
        return false;
    }
    title = newTitle;
    return true;
}

bool NoticePost::setText(const std::string& newText) {
    if (newText.empty() || newText.size() > 300) {
        return false;
    }
    text = newText;
    return true;
}

int NoticePost::getKindTag() const {
    return 5;
}

// notices hamesha feed ke top par rehte hain
bool NoticePost::isPinned() const {
    return true;
}

float NoticePost::getBodyHeight(float width) const {
    return 56 + measureWrapped(text, width - 48, 16);
}

void NoticePost::drawBody(const DrawContext& ctx, float y) const {
    DrawRectangleRec(Rectangle{ctx.x + 12, y + 4, ctx.width - 24, getBodyHeight(ctx.width) - 8}, Theme::get().subtleBackground());
    DrawRectangleRec(Rectangle{ctx.x + 12, y + 4, 5, getBodyHeight(ctx.width) - 8}, Theme::get().warning());
    drawLabel("NOTICE: " + title, ctx.x + 28, y + 16, 18, Theme::get().text());
    drawWrapped(text, ctx.x + 28, y + 44, ctx.width - 56, 16, Theme::get().text());
}

void NoticePost::write(std::ostream& out) const {
    Post::write(out);
    writeString(out, title);
    writeString(out, text);
}

bool NoticePost::read(std::istream& in) {
    return Post::read(in) && readString(in, title) && readString(in, text);
}

std::string NoticePost::getEditableText() const {
    return text;
}

bool NoticePost::setEditableText(const std::string& newText) {
    return setText(newText);
}
