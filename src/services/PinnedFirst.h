#pragma once
#include "services/FeedOrder.h"

//pinned posts go first and the other order decides the rest
class PinnedFirst : public FeedOrder {
private:
    const FeedOrder& inner;
public:
    PinnedFirst(const FeedOrder& other);
    bool operator()(const Post& a, const Post& b) const override;
};
