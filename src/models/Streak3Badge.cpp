#include "models/Streak3Badge.h"

std::string Streak3Badge::getName() const {
    return "3 Day Streak";
}

bool Streak3Badge::isEarned(const UserStats& stats) const {
    return stats.streak >= 3;
}
