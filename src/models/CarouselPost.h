#pragma once
#include "models/Post.h"

class CarouselPost : public Post {
private:
    std::string images[5];
    int count;
    int current;
public:
    static const int MAX_IMAGES = 5;
    CarouselPost();
    bool addImage(const std::string& name);
    int getCount() const;

    // is se post i likh kar picture number i mil jati hai
    const std::string& operator[](int index) const;
    int getKindTag() const override;
    int getImageCount() const override;
    const std::string& getImageAt(int index) const override;
    float getBodyHeight(float width) const override;
    void drawBody(const DrawContext& ctx, float y) const override;
    bool onClick(const DrawContext& ctx, float y, Vector2 mouse) override;
    void write(std::ostream& out) const override;
    bool read(std::istream& in) override;
};
