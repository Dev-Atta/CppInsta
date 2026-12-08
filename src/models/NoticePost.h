#pragma once
#include "models/Post.h"

class NoticePost : public Post {
private:
    std::string title;
    std::string text;
public:
    bool setTitle(const std::string& newTitle);
    bool setText(const std::string& newText);
    int getKindTag() const override;
    std::string getEditableText() const override;
    bool setEditableText(const std::string& newText) override;
    bool isPinned() const override;
    float getBodyHeight(float width) const override;
    void drawBody(const DrawContext& ctx, float y) const override;
    void write(std::ostream& out) const override;
    bool read(std::istream& in) override;
};
