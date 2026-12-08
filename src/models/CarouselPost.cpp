#include "models/CarouselPost.h"
#include "core/BinaryIO.h"
#include "core/DrawHelper.h"
#include "core/Theme.h"

CarouselPost::CarouselPost() {
    count = 0;
    current = 0;
}

bool CarouselPost::addImage(const std::string& name) {
    if (count == MAX_IMAGES) {
        return false;
    }
    images[count] = name;
    count++;
    return true;
}

int CarouselPost::getCount() const {
    return count;
}

const std::string& CarouselPost::operator[](int index) const {
    return images[index];
}

int CarouselPost::getKindTag() const {
    return 3;
}

float CarouselPost::getBodyHeight(float width) const {
    return width;
}

void CarouselPost::drawBody(const DrawContext& ctx, float y) const {
    if (count == 0) {
        return;
    }
    drawPicture(ctx.textures->getTexture(images[current]), Rectangle{ctx.x, y, ctx.width, ctx.width});
    // har picture ka ek dot aur current wala bara
    float dotsX = ctx.x + ctx.width / 2 - count * 8;
    for (int i = 0; i < count; i++) {
        float radius = 3;
        Color color = Theme::get().border();
        if (i == current) {
            radius = 5;
            color = Theme::get().accent();
        }
        DrawCircleV(Vector2{dotsX + i * 16 + 8, y + ctx.width - 14}, radius, color);
    }
    // arrows only show when there is a picture on that side
    float middleY = y + ctx.width / 2;
    if (current > 0) {
        DrawCircleV(Vector2{ctx.x + 24, middleY}, 16, Theme::get().card());
        drawLabel("<", ctx.x + 19, middleY - 10, 20, Theme::get().text());
    }
    if (current < count - 1) {
        DrawCircleV(Vector2{ctx.x + ctx.width - 24, middleY}, 16, Theme::get().card());
        drawLabel(">", ctx.x + ctx.width - 29, middleY - 10, 20, Theme::get().text());
    }
}

// right half aage le jata hai aur left half peeche
bool CarouselPost::onClick(const DrawContext& ctx, float y, Vector2 mouse) {
    if (mouse.x > ctx.x + ctx.width / 2) {
        if (current < count - 1) {
            current++;
        }
    } else if (current > 0) {
        current--;
    }
    return false;
}

void CarouselPost::write(std::ostream& out) const {
    Post::write(out);
    writeInt(out, count);
    for (int i = 0; i < count; i++) {
        writeString(out, images[i]);
    }
}

bool CarouselPost::read(std::istream& in) {
    if (!Post::read(in) || !readInt(in, count)) {
        return false;
    }
    if (count < 0 || count > MAX_IMAGES) {
        return false;
    }
    for (int i = 0; i < count; i++) {
        if (!readString(in, images[i])) {
            return false;
        }
    }
    return true;
}

int CarouselPost::getImageCount() const {
    return count;
}

const std::string& CarouselPost::getImageAt(int index) const {
    return images[index];
}
