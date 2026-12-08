#pragma once
#include "models/Badge.h"

class FirstPostBadge : public Badge {
public:
    std::string getName() const override;
    bool isEarned(const UserStats& stats) const override;
};
