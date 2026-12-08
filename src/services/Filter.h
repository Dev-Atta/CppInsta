#pragma once
#include <string>
#include "raylib.h"

//abstract: each filter changes the picture in its own way
class Filter {
protected:
    int strength;
public:
    Filter();
    virtual ~Filter();

    //0 to 100 and 50 is the middle
    //returns the filter itself so calls can be chained
    Filter& setStrength(int value);
    int getStrength() const;
    virtual void apply(Image& image) const = 0;
};
