#pragma once
#include <string>
#include "models/Post.h"

enum PostKind {
    POST_PHOTO = 1,
    POST_TEXT = 2,
    POST_CAROUSEL = 3,
    POST_POLL = 4,
    POST_NOTICE = 5,
    POST_LOST_FOUND = 6
};

class PostFactory {
public:
    //makes the right kind of post from its tag or nullptr for an unknown tag
    static Post* create(int tag);

    //each one fills in a new post and returns nullptr when the input is not valid
    static Post* createPhoto(const std::string& imageName, const std::string& caption);
    static Post* createText(const std::string& text);
    static Post* createCarousel(const std::string imageNames[], int count, const std::string& caption);
    static Post* createPoll(const std::string& question, const std::string options[], int count);
    static Post* createLostFound(const std::string& item, const std::string& place);
    static Post* createNotice(const std::string& title, const std::string& text);
};
