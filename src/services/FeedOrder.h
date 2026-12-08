#pragma once
#include "models/Post.h"

//a functor: an object that is called like a function
class FeedOrder {
public:
    virtual ~FeedOrder();

    //true when a should be shown before b
    virtual bool operator()(const Post& a, const Post& b) const = 0;
};
