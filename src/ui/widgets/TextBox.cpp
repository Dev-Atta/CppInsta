#include "ui/widgets/TextBox.h"
#include "core/DrawHelper.h"
#include "core/Theme.h"

TextBox::TextBox(const std::string& hint, size_t maxChars, bool isPassword) : Widget(0, 0, 0, 0) {
    text = "";
    placeholder = hint;
    maxLength = maxChars;
    password = isPassword;
    focused = false;
}

const std::string& TextBox::getText() const {return text;}

void TextBox::setText(const std::string& newText) {text = newText;}

void TextBox::setPlaceholder(const std::string& hint) {placeholder = hint;}

void TextBox::setMaxLength(size_t maxChars) {
    maxLength = maxChars;
    if (text.size() > maxLength) {text.resize(maxLength);}
}

void TextBox::clear() {text = "";}

bool TextBox::isFocused() const {return focused;}

void TextBox::update() {
    Widget::update();
    if (hovered) {
        SetMouseCursor(MOUSE_CURSOR_IBEAM);
    }
    //clicking inside focuses the box and clicking anywhere else unfocuses it
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {focused = hovered;}
    if (!focused) {
        return;
    }
    //typed characters wait in a queue so read until it is empty
    while (true) {
        int key = GetCharPressed();
        if (key == 0) {
            break;
        }
        if (key >= 32 && key <= 126 && text.size() < maxLength) {text += (char)key;}
    }
    if (IsKeyPressed(KEY_BACKSPACE) || IsKeyPressedRepeat(KEY_BACKSPACE)) {
        if (!text.empty()) {text.pop_back();}
    }
}

void TextBox::draw() const {
    DrawRectangleRounded(bounds, 0.25f, 8, Theme::get().card());
    if (focused) {
        DrawRectangleRoundedLinesEx(bounds, 0.25f, 8, 2, Theme::get().link());
    } else {
        DrawRectangleRoundedLinesEx(bounds, 0.25f, 8, 1.5f, Theme::get().border());
    }
    float size = 18;
    float textY = bounds.y + (bounds.height - size) / 2;
    if (text.empty()) {drawLabel(placeholder, bounds.x + 12, textY, size, Theme::get().secondaryText());}
    std::string shown = text;
    if (password) {
        shown = std::string(text.size(), '*');
    }
    //when the text is too wide only the end of it is shown
    for (int i = 0; i < 300; i++) {
        if (measureLabel(shown, size) <= bounds.width - 28) {break;}
        shown.erase(0, 1);
    }
    drawLabel(shown, bounds.x + 12, textY, size, Theme::get().text());
    if (focused) {
        float caretX = bounds.x + 13 + measureLabel(shown, size);
        DrawRectangleRec(Rectangle{caretX, textY, 2, size}, Theme::get().link());
    }
}

void TextBox::setFocused(bool value) {focused = value;}
