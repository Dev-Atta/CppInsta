#include "models/TextPost.h"
#include "core/BinaryIO.h"
#include "core/DrawHelper.h"
#include "core/Theme.h"

bool TextPost::setText(const std::string& newText) {
    if (newText.empty() || newText.size() > MAX_LENGTH) {
        return false;
    }
    text = newText;
    return true;
}

const std::string& TextPost::getText() const {
    return text;
}

int TextPost::getKindTag() const {
    return 2;
}

float TextPost::getBodyHeight(float width) const {
    return measureWrapped(text, width - 48, 20) + 48;
}

void TextPost::drawBody(const DrawContext& ctx, float y) const {
    DrawRectangleRec(Rectangle{ctx.x, y, ctx.width, getBodyHeight(ctx.width)}, Theme::get().subtleBackground());
    drawRichText(text, ctx.x + 24, y + 24, ctx.width - 48, 20, Theme::get().text());
}

std::string TextPost::getBodyWordAt(const DrawContext& ctx, float y, Vector2 mouse) const {
    return findWordAt(text, ctx.x + 24, y + 24, ctx.width - 48, 20, mouse);
}

void TextPost::write(std::ostream& out) const {
    Post::write(out);
    writeString(out, text);
}

bool TextPost::read(std::istream& in) {
    return Post::read(in) && readString(in, text);
}

std::string TextPost::getEditableText() const {
    return text;
}

bool TextPost::setEditableText(const std::string& newText) {
    return setText(newText);
}
