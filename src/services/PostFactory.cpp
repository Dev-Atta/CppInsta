#include "services/PostFactory.h"
#include "models/PhotoPost.h"
#include "models/TextPost.h"
#include "models/CarouselPost.h"
#include "models/PollPost.h"
#include "models/NoticePost.h"
#include "models/LostFoundPost.h"

Post* PostFactory::create(int tag) {
    if (tag == POST_PHOTO) {
        return new PhotoPost();
    }
    if (tag == POST_TEXT) {
        return new TextPost();
    }
    if (tag == POST_CAROUSEL) {
        return new CarouselPost();
    }
    if (tag == POST_POLL) {
        return new PollPost();
    }
    if (tag == POST_NOTICE) {
        return new NoticePost();
    }
    if (tag == POST_LOST_FOUND) {
        return new LostFoundPost();
    }
    return nullptr;
}

Post* PostFactory::createPhoto(const std::string& imageName, const std::string& caption) {
    if (imageName.empty()) {
        return nullptr;
    }
    PhotoPost* post = new PhotoPost();
    post->setImage(imageName);
    post->setCaption(caption);
    return post;
}

Post* PostFactory::createText(const std::string& text) {
    TextPost* post = new TextPost();
    if (!post->setText(text)) {
        delete post;
        return nullptr;
    }
    return post;
}

Post* PostFactory::createCarousel(const std::string imageNames[], int count, const std::string& caption) {
    if (count == 0) {
        return nullptr;
    }
    CarouselPost* post = new CarouselPost();
    for (int i = 0; i < count; i++) {
        post->addImage(imageNames[i]);
    }
    post->setCaption(caption);
    return post;
}

//empty option boxes are skipped and a poll needs at least two real options
Post* PostFactory::createPoll(const std::string& question, const std::string options[], int count) {
    PollPost* post = new PollPost();
    if (!post->setQuestion(question)) {
        delete post;
        return nullptr;
    }
    for (int i = 0; i < count; i++) {
        post->addOption(options[i]);
    }
    if (post->getOptionCount() < 2) {
        delete post;
        return nullptr;
    }
    return post;
}

Post* PostFactory::createLostFound(const std::string& item, const std::string& place) {
    LostFoundPost* post = new LostFoundPost();
    if (!post->setItem(item) || !post->setPlace(place)) {
        delete post;
        return nullptr;
    }
    return post;
}

Post* PostFactory::createNotice(const std::string& title, const std::string& text) {
    NoticePost* post = new NoticePost();
    if (!post->setTitle(title) || !post->setText(text)) {
        delete post;
        return nullptr;
    }
    return post;
}
