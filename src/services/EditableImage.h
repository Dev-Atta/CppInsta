#pragma once
#include <string>
#include "raylib.h"
#include "services/Filter.h"

//owns pixel memory so it needs the rule of three
class EditableImage {
private:
    Image original;
    Image current;
    void freeImages();
    void copyFrom(const EditableImage& other);
public:
    EditableImage();
    EditableImage(const EditableImage& other);
    EditableImage& operator=(const EditableImage& other);
    ~EditableImage();

    //loads a file then crops it to a square and shrinks it to 600 x 600
    bool load(const std::string& path);
    bool isLoaded() const;
    void applyFilter(const Filter& filter);
    void removeFilter();

    //turns the picture a quarter turn clockwise, filters are applied again afterwards
    void rotateClockwise();
    const Image& getImage() const;
};
