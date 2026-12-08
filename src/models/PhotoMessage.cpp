#include "models/PhotoMessage.h"
#include "core/BinaryIO.h"
#include "core/DrawHelper.h"

void PhotoMessage::setImageName(const std::string& name) {
    imageName = name;
}

const std::string& PhotoMessage::getImageName() const {
    return imageName;
}

int PhotoMessage::getKindTag() const {
    return 2;
}

std::string PhotoMessage::getPreview() const {
    return "[picture]";
}

float PhotoMessage::getBubbleWidth(float maxWidth) const {
    return maxWidth;
}

float PhotoMessage::getBubbleHeight(float maxWidth) const {
    return maxWidth * 0.75f;
}

void PhotoMessage::drawBubble(const DrawContext& ctx, Rectangle area, bool mine) const {
    Rectangle inner = {area.x + 4, area.y + 4, area.width - 8, area.height - 8};
    drawPicture(ctx.textures->getTexture(imageName), inner);
}

void PhotoMessage::write(std::ostream& out) const {
    Message::write(out);
    writeString(out, imageName);
}

bool PhotoMessage::read(std::istream& in) {
    return Message::read(in) && readString(in, imageName);
}
