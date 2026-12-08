#pragma once
#include <string>

#include "core/TextureProvider.h"

struct DrawContext {
    float x;
    float y;
    float width;
    int viewerId;
    std::string authorName;
    TextureProvider* textures;
    bool canDelete;    
    bool compact; //  draw only the body 
};
