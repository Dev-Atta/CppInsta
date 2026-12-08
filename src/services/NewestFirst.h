#pragma once
#include "services/FeedOrder.h"

class NewestFirst : public FeedOrder {
public:
    bool operator()(const Post& a, const Post& b) const override;
};
