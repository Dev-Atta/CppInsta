#pragma once
#include <string>
#include "core/TextureProvider.h"

//loads each picture once and keeps it so drawing is fast
class ImageStore : public TextureProvider {
private:
    //OWNS the textures and unloads them in clear()
    std::string* names;
    Texture2D* textures;
    int count;
    int capacity;
    int saved;
    void grow();

    //private and never written so a store cannot be copied
    ImageStore(const ImageStore& other);
    ImageStore& operator=(const ImageStore& other);
public:
    ImageStore();
    ~ImageStore() override;
    Texture2D getTexture(const std::string& name) override;

    //saves a picture into the posts folder and returns its file name or "" on failure
    std::string saveImage(const Image& image);

    //turns a saved picture a quarter turn clockwise and returns false on failure
    bool rotateImage(const std::string& name);
    void clear();
};
