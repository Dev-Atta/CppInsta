#pragma once
#include "models/Message.h"

class TextMessage : public Message {
private:
    std::string text;
public:
    static const int MAX_LENGTH = 300;
    bool setText(const std::string& newText);
    const std::string& getText() const;
    int getKindTag() const override;
    std::string getPreview() const override;
    float getBubbleWidth(float maxWidth) const override;
    float getBubbleHeight(float maxWidth) const override;
    void drawBubble(const DrawContext& ctx, Rectangle area, bool mine) const override;
    void write(std::ostream& out) const override;
    bool read(std::istream& in) override;
};
