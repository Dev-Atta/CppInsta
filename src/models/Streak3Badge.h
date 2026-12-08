#pragma once
#include "models/Badge.h"

class Streak3Badge : public Badge {
public:
    std::string getName() const override;
    bool isEarned(const UserStats& stats) const override;
};
