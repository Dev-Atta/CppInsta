#pragma once
#include <string>
#include "raylib.h"

class TextureProvider {
public:
    virtual ~TextureProvider();
    virtual Texture2D getTexture(const std::string& name) = 0;
};
