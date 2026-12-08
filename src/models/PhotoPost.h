#pragma once
#include "models/Post.h"

class PhotoPost : public Post {
private:
    std::string imageName;
public:
    void setImage(const std::string& name);
    const std::string& getImage() const;
    int getKindTag() const override;
    int getImageCount() const override;
    const std::string& getImageAt(int index) const override;
    float getBodyHeight(float width) const override;
    void drawBody(const DrawContext& ctx, float y) const override;
    void write(std::ostream& out) const override;
    bool read(std::istream& in) override;
};
