#pragma once
#include "models/Badge.h"

class Streak7Badge : public Badge {
public:
    std::string getName() const override;
    bool isEarned(const UserStats& stats) const override;
};
