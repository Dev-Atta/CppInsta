#pragma once
#include "models/Post.h"

class TextPost : public Post {
private:
    std::string text;
public:
    static const int MAX_LENGTH = 200;
    bool setText(const std::string& newText);
    const std::string& getText() const;
    int getKindTag() const override;
    std::string getEditableText() const override;
    bool setEditableText(const std::string& newText) override;
    std::string getBodyWordAt(const DrawContext& ctx, float y, Vector2 mouse) const override;
    float getBodyHeight(float width) const override;
    void drawBody(const DrawContext& ctx, float y) const override;
    void write(std::ostream& out) const override;
    bool read(std::istream& in) override;
};
