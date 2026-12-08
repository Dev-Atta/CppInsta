#include "models/LostFoundPost.h"
#include "core/BinaryIO.h"
#include "core/DrawHelper.h"
#include "core/Theme.h"

LostFoundPost::LostFoundPost() {
    claimed = false;
}

bool LostFoundPost::setItem(const std::string& text) {
    if (text.empty() || text.size() > 60) {
        return false;
    }
    item = text;
    return true;
}

bool LostFoundPost::setPlace(const std::string& text) {
    if (text.empty() || text.size() > 60) {
        return false;
    }
    place = text;
    return true;
}

const std::string& LostFoundPost::getItem() const {
    return item;
}

const std::string& LostFoundPost::getPlace() const {
    return place;
}

bool LostFoundPost::isClaimed() const {
    return claimed;
}

bool LostFoundPost::claim(int userId) {
    if (claimed || userId != getAuthorId()) {
        return false;
    }
    claimed = true;
    return true;
}

int LostFoundPost::getKindTag() const {
    return 6;
}

std::string LostFoundPost::getEditableText() const {
    return item;
}

bool LostFoundPost::setEditableText(const std::string& newText) {
    return setItem(newText);
}

float LostFoundPost::getBodyHeight(float width) const {
    return 130;
}

void LostFoundPost::drawBody(const DrawContext& ctx, float y) const {
    DrawRectangleRec(Rectangle{ctx.x + 12, y + 4, ctx.width - 24, 122}, Theme::get().subtleBackground());
    DrawRectangleRec(Rectangle{ctx.x + 12, y + 4, 5, 122}, Theme::get().secondaryAccent());
    drawLabel("LOST AND FOUND", ctx.x + 28, y + 14, 14, Theme::get().secondaryText());
    drawLabel(item, ctx.x + 28, y + 36, 20, Theme::get().text());
    drawLabel("Place: " + place, ctx.x + 28, y + 64, 16, Theme::get().text());
    if (claimed) {
        drawLabel("CLAIMED", ctx.x + 28, y + 92, 16, Theme::get().success());
    } else if (ctx.viewerId == getAuthorId()) {
        drawLabel("OPEN - tap here to mark as claimed", ctx.x + 28, y + 92, 16, Theme::get().link());
    } else {
        drawLabel("OPEN", ctx.x + 28, y + 92, 16, Theme::get().warning());
    }
}

bool LostFoundPost::onClick(const DrawContext& ctx, float y, Vector2 mouse) {
    return claim(ctx.viewerId);
}

void LostFoundPost::write(std::ostream& out) const {
    Post::write(out);
    writeString(out, item);
    writeString(out, place);
    writeInt(out, claimed);
}

bool LostFoundPost::read(std::istream& in) {
    int flag = 0;
    if (!Post::read(in) || !readString(in, item) || !readString(in, place) || !readInt(in, flag)) {
        return false;
    }
    claimed = flag != 0;
    return true;
}
