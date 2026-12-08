#include "core/DrawHelper.h"
#include "core/Theme.h"

void drawLabel(const std::string& text, float x, float y, float size, Color color) {
    DrawTextEx(GetFontDefault(), text.c_str(), Vector2{x, y}, size, size / 10, color);
}

float measureLabel(const std::string& text, float size) {
    Vector2 area = MeasureTextEx(GetFontDefault(), text.c_str(), size, size / 10);
    return area.x;
}

enum LayoutMode {
    LAYOUT_MEASURE = 0,
    LAYOUT_DRAW = 1,
    LAYOUT_RICH = 2,
    LAYOUT_FIND = 3
};

static bool isTagWord(const std::string& word) {
    return word.size() > 1 && (word[0] == '#' || word[0] == '@');
}


// handles one finished line: draws it, draws it with coloured tags or looks for the word under the mouse
static void handleLine(const std::string& line, float x, float y, float size, Color color, int mode, Vector2 mouse, std::string& found) {
    if (mode == LAYOUT_DRAW) {
        drawLabel(line, x, y, size, color);
        return;
    }
   
   
    if (mode == LAYOUT_MEASURE) {
        return;
    }
   
   
   
    bool onThisLine = mode == LAYOUT_FIND && mouse.y >= y && mouse.y < y + size + 6;
    std::string before = "";
    std::string word = "";
    for (size_t i = 0; i <= line.size(); i++) {
        if (i < line.size() && line[i] != ' ') {
            word += line[i];
            continue;
        }
        if (!word.empty()) {
            float wordX = x + measureLabel(before, size);
            if (!before.empty()) {
                wordX = x + measureLabel(before + " ", size);
            }
            float wordWidth = measureLabel(word, size);
            if (mode == LAYOUT_RICH) {
                Color wordColor = color;
                if (isTagWord(word)) {
                    wordColor = Theme::get().link();
                }
                drawLabel(word, wordX, y, size, wordColor);
            } else if (onThisLine && mouse.x >= wordX && mouse.x < wordX + wordWidth) {
                found = word;
            }
            if (before.empty()) {
                before = word;
            } else {
                before = before + " " + word;
            }
            word = "";
        }
    }
}

// measures the text and, depending on the mode, draws it plain, draws it rich or finds the word at the mouse
static float layoutWrapped(const std::string& text, float x, float y, float width, float size, Color color, int mode, Vector2 mouse, std::string& found) {
    float lineHeight = size + 6;
    float cursorY = y;
    std::string line = "";
    std::string word = "";
    for (size_t i = 0; i <= text.size(); i++) {
       
       
        // the end of the text counts as a space so the last word is handled
       
        char c = ' ';
        if (i < text.size()) {
            c = text[i];
        }
        if (c != ' ' && c != '\n') {
            word += c;
            continue;
        }
        if (!word.empty()) {
            std::string attempt = word;
            if (!line.empty()) {
                attempt = line + " " + word;
            }
            if (!line.empty() && measureLabel(attempt, size) > width) {
                handleLine(line, x, cursorY, size, color, mode, mouse, found);
                cursorY += lineHeight;
                line = word;
            } else {
                line = attempt;
            }
            word = "";
        }
        if (c == '\n') {
            handleLine(line, x, cursorY, size, color, mode, mouse, found);
            cursorY += lineHeight;
            line = "";
        }
    }
    if (!line.empty()) {
        handleLine(line, x, cursorY, size, color, mode, mouse, found);
        cursorY += lineHeight;
    }
    return cursorY - y;
}

float measureWrapped(const std::string& text, float width, float size) {
    std::string unused = "";
    return layoutWrapped(text, 0, 0, width, size, WHITE, LAYOUT_MEASURE, Vector2{0, 0}, unused);
}

float drawWrapped(const std::string& text, float x, float y, float width, float size, Color color) {
    std::string unused = "";
    return layoutWrapped(text, x, y, width, size, color, LAYOUT_DRAW, Vector2{0, 0}, unused);
}

float drawRichText(const std::string& text, float x, float y, float width, float size, Color color) {
    std::string unused = "";
    return layoutWrapped(text, x, y, width, size, color, LAYOUT_RICH, Vector2{0, 0}, unused);
}

// returns the #tag or @name under the mouse or an empty string
std::string findWordAt(const std::string& text, float x, float y, float width, float size, Vector2 mouse) {
    std::string found = "";
    layoutWrapped(text, x, y, width, size, WHITE, LAYOUT_FIND, mouse, found);
    return found;
}

// two circles and a triangle make the heart shape
void drawHeart(float x, float y, float size, Color color) {
    float radius = size * 0.27f;
    DrawCircleV(Vector2{x + size * 0.3f, y + size * 0.32f}, radius, color);
    DrawCircleV(Vector2{x + size * 0.7f, y + size * 0.32f}, radius, color);
    DrawTriangle(Vector2{x + size * 0.04f, y + size * 0.4f}, Vector2{x + size * 0.5f, y + size * 0.95f}, Vector2{x + size * 0.96f, y + size * 0.4f}, color);
}

// a texture with id 0 failed to load so a grey box is shown instead
void drawPicture(Texture2D texture, Rectangle area) {
    if (texture.id == 0) {
        DrawRectangleRec(area, GRAY);
        drawLabel("picture missing", area.x + 12, area.y + 12, 16, WHITE);
        return;
    }
    Rectangle source = {0, 0, (float)texture.width, (float)texture.height};
    DrawTexturePro(texture, source, area, Vector2{0, 0}, 0, WHITE);
}

// a coloured circle with the first letter of the name
void drawAvatar(float centerX, float centerY, float radius, const std::string& name, int seed) {
    Color colors[4] = {Theme::get().accent(), Theme::get().secondaryAccent(), Theme::get().link(), Theme::get().success()};
    DrawCircleV(Vector2{centerX, centerY}, radius, colors[seed % 4]);
    if (name.empty()) {
        return;
    }
    char letter = name[0];
    if (letter >= 'a' && letter <= 'z') {
        letter = letter - 32;
    }
    std::string text(1, letter);
    float size = radius * 1.1f;
    drawLabel(text, centerX - measureLabel(text, size) / 2, centerY - size / 2, size, Theme::get().onAccent());
}
