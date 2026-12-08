#include "models/FirstPostBadge.h"

std::string FirstPostBadge::getName() const {
    return "First Post";
}

bool FirstPostBadge::isEarned(const UserStats& stats) const {
    return stats.postCount >= 1;
}
