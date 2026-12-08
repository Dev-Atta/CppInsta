#pragma once
#include <string>
#include "raylib.h"

void drawLabel(const std::string& text, float x, float y, float size, Color color);
float measureLabel(const std::string& text, float size);
float measureWrapped(const std::string& text, float width, float size);
float drawWrapped(const std::string& text, float x, float y, float width, float size, Color color);
// like drawWrapped but words starting with # or @ get the link colour
float drawRichText(const std::string& text, float x, float y, float width, float size, Color color);
// the word under the mouse for text drawn with drawRichText, empty when there is none
std::string findWordAt(const std::string& text, float x, float y, float width, float size, Vector2 mouse);
void drawHeart(float x, float y, float size, Color color);
void drawPicture(Texture2D texture, Rectangle area);
void drawAvatar(float centerX, float centerY, float radius, const std::string& name, int seed);
