#pragma once
#include <string>
#include "ui/widgets/Widget.h"

class TextBox : public Widget {
private:
    std::string text;
    std::string placeholder;
    size_t maxLength;
    bool password;
    bool focused;
public:
    TextBox(const std::string& hint, size_t maxChars, bool isPassword);
    const std::string& getText() const;
    void setText(const std::string& newText);
    void setPlaceholder(const std::string& hint);
    void setMaxLength(size_t maxChars);
    void clear();
    bool isFocused() const;
    void setFocused(bool value);
    void update() override;
    void draw() const override;
};
