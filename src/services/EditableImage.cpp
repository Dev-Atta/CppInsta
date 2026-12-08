#include "services/EditableImage.h"

const int PICTURE_SIZE = 600;

EditableImage::EditableImage() {
    original = Image{nullptr, 0, 0, 0, 0};
    current = Image{nullptr, 0, 0, 0, 0};
}

EditableImage::EditableImage(const EditableImage& other) {copyFrom(other);}

EditableImage& EditableImage::operator=(const EditableImage& other) {
    if (this != &other) {
        freeImages();
        copyFrom(other);
    }
    return *this;
}

EditableImage::~EditableImage() {freeImages();}

void EditableImage::freeImages() {
    if (original.data != nullptr) {
        UnloadImage(original);
    }
    if (current.data != nullptr) {
        UnloadImage(current);
    }
    original = Image{nullptr, 0, 0, 0, 0};
    current = Image{nullptr, 0, 0, 0, 0};
}

//ImageCopy makes a brand new pixel array so both objects own their own
void EditableImage::copyFrom(const EditableImage& other) {
    original = Image{nullptr, 0, 0, 0, 0};
    current = Image{nullptr, 0, 0, 0, 0};
    if (other.original.data != nullptr) {
        original = ImageCopy(other.original);
        current = ImageCopy(other.current);
    }
}

bool EditableImage::load(const std::string& path) {
    Image loaded = LoadImage(path.c_str());
    if (loaded.data == nullptr) {
        return false;
    }
    freeImages();
    ImageFormat(&loaded, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);

    //keep the middle square part of the picture
    int side = loaded.width;
    if (loaded.height < side) {
        side = loaded.height;
    }
    Rectangle middle = {(float)(loaded.width - side) / 2, (float)(loaded.height - side) / 2, (float)side, (float)side};
    ImageCrop(&loaded, middle);
    ImageResize(&loaded, PICTURE_SIZE, PICTURE_SIZE);
    original = loaded;
    current = ImageCopy(original);
    return true;
}

void EditableImage::rotateClockwise() {
    if (original.data == nullptr) {
        return;
    }
    ImageRotateCW(&original);
    UnloadImage(current);
    current = ImageCopy(original);
}

bool EditableImage::isLoaded() const {return original.data != nullptr;}

//filters always start again from the original so they never pile up
void EditableImage::applyFilter(const Filter& filter) {
    removeFilter();
    filter.apply(current);
}

void EditableImage::removeFilter() {
    if (original.data == nullptr) {
        return;
    }
    UnloadImage(current);
    current = ImageCopy(original);
}

const Image& EditableImage::getImage() const {return current;}
