#pragma once
#include "models/Post.h"

// a lost or found item on campus that the poster can mark as claimed
class LostFoundPost : public Post {
private:
    std::string item;
    std::string place;
    bool claimed;
public:
    LostFoundPost();
    bool setItem(const std::string& text);
    bool setPlace(const std::string& text);
    const std::string& getItem() const;
    const std::string& getPlace() const;
    bool isClaimed() const;

    // sirf post karne wala claim kar sakta hai aur woh bhi jab tak item open hai
    bool claim(int userId);
    int getKindTag() const override;
    std::string getEditableText() const override;
    bool setEditableText(const std::string& newText) override;
    float getBodyHeight(float width) const override;
    void drawBody(const DrawContext& ctx, float y) const override;
    bool onClick(const DrawContext& ctx, float y, Vector2 mouse) override;
    void write(std::ostream& out) const override;
    bool read(std::istream& in) override;
};
