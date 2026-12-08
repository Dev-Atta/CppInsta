#include "models/TextMessage.h"
#include "core/BinaryIO.h"
#include "core/DrawHelper.h"
#include "core/Theme.h"

bool TextMessage::setText(const std::string& newText) {
    if (newText.empty() || newText.size() > MAX_LENGTH) {
        return false;
    }
    text = newText;
    return true;
}

const std::string& TextMessage::getText() const {
    return text;
}

int TextMessage::getKindTag() const {
    return 1;
}

std::string TextMessage::getPreview() const {
    if (text.size() > 30) {
        return text.substr(0, 30) + "...";
    }
    return text;
}

// short messages get a small bubble and long ones use the full width
float TextMessage::getBubbleWidth(float maxWidth) const {
    float wanted = measureLabel(text, 17) + 24;
    if (wanted > maxWidth) {
        return maxWidth;
    }
    return wanted;
}

float TextMessage::getBubbleHeight(float maxWidth) const {
    return measureWrapped(text, maxWidth - 24, 17) + 20;
}

void TextMessage::drawBubble(const DrawContext& ctx, Rectangle area, bool mine) const {
    Color color = Theme::get().text();
    if (mine) {
        color = Theme::get().onAccent();
    }
    drawWrapped(text, area.x + 12, area.y + 10, area.width - 24, 17, color);
}

void TextMessage::write(std::ostream& out) const {
    Message::write(out);
    writeString(out, text);
}

bool TextMessage::read(std::istream& in) {
    return Message::read(in) && readString(in, text);
}
