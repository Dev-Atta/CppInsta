#pragma once
#include "services/FeedOrder.h"

class MostLiked : public FeedOrder {
public:
    bool operator()(const Post& a, const Post& b) const override;
};
