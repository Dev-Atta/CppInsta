#include "services/ImageStore.h"
#include "core/Time.h"

const std::string IMAGE_FOLDER = "images/posts/";

ImageStore::ImageStore() {
    capacity = 8;
    count = 0;
    saved = 0;
    names = new std::string[capacity];
    textures = new Texture2D[capacity];
}

ImageStore::~ImageStore() {
    clear();
    delete[] names;
    delete[] textures;
}

void ImageStore::grow() {
    capacity = capacity * 2;
    std::string* biggerNames = new std::string[capacity];
    Texture2D* biggerTextures = new Texture2D[capacity];
    for (int i = 0; i < count; i++) {
        biggerNames[i] = names[i];
        biggerTextures[i] = textures[i];
    }
    delete[] names;
    delete[] textures;
    names = biggerNames;
    textures = biggerTextures;
}

Texture2D ImageStore::getTexture(const std::string& name) {
    for (int i = 0; i < count; i++) {
        if (names[i] == name) {
            return textures[i];
        }
    }
    if (count == capacity) {
        grow();
    }
    names[count] = name;
    textures[count] = LoadTexture((IMAGE_FOLDER + name).c_str());
    count++;
    return textures[count - 1];
}

std::string ImageStore::saveImage(const Image& image) {
    MakeDirectory(IMAGE_FOLDER.c_str());
    std::string name = "img" + std::to_string(Time::now().getSeconds()) + "_" + std::to_string(saved) + ".png";
    saved++;
    if (!ExportImage(image, (IMAGE_FOLDER + name).c_str())) {return "";}
    return name;
}

bool ImageStore::rotateImage(const std::string& name) {
    std::string path = IMAGE_FOLDER + name;
    Image image = LoadImage(path.c_str());
    if (image.data == nullptr) {
        return false;
    }
    ImageRotateCW(&image);
    bool done = ExportImage(image, path.c_str());
    UnloadImage(image);
    //the old texture is thrown away so it is loaded again from the new file
    for (int i = 0; i < count; i++) {
        if (names[i] == name) {
            UnloadTexture(textures[i]);
            textures[i] = LoadTexture(path.c_str());
        }
    }
    return done;
}

void ImageStore::clear() {
    for (int i = 0; i < count; i++) {
        if (textures[i].id != 0) {
            UnloadTexture(textures[i]);
        }
    }
    count = 0;
}
