#include "models/Streak7Badge.h"

std::string Streak7Badge::getName() const {
    return "7 Day Streak";
}

bool Streak7Badge::isEarned(const UserStats& stats) const {
    return stats.streak >= 7;
}
