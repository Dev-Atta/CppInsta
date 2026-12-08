#include "models/PhotoPost.h"
#include "core/BinaryIO.h"
#include "core/DrawHelper.h"

void PhotoPost::setImage(const std::string& name) {
    imageName = name;
}

const std::string& PhotoPost::getImage() const {
    return imageName;
}

int PhotoPost::getKindTag() const {
    return 1;
}

// pictures are square so the height equals the width
float PhotoPost::getBodyHeight(float width) const {
    return width;
}

void PhotoPost::drawBody(const DrawContext& ctx, float y) const {
    drawPicture(ctx.textures->getTexture(imageName), Rectangle{ctx.x, y, ctx.width, ctx.width});
}

void PhotoPost::write(std::ostream& out) const {
    Post::write(out);
    writeString(out, imageName);
}

bool PhotoPost::read(std::istream& in) {
    return Post::read(in) && readString(in, imageName);
}

int PhotoPost::getImageCount() const {
    return 1;
}

const std::string& PhotoPost::getImageAt(int index) const {
    return imageName;
}
