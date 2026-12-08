#pragma once
#include "models/Message.h"

class PhotoMessage : public Message {
private:
    std::string imageName;
public:
    void setImageName(const std::string& name);
    const std::string& getImageName() const;
    int getKindTag() const override;
    std::string getPreview() const override;
    float getBubbleWidth(float maxWidth) const override;
    float getBubbleHeight(float maxWidth) const override;
    void drawBubble(const DrawContext& ctx, Rectangle area, bool mine) const override;
    void write(std::ostream& out) const override;
    bool read(std::istream& in) override;
};
