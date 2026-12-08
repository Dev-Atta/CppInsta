#include "models/FollowNotification.h"

int FollowNotification::getKindTag() const {
    return 3;
}

std::string FollowNotification::getText(const std::string& actorName) const {
    return actorName + " started following you";
}

Target FollowNotification::getTarget() const {
    return Target{TARGET_PROFILE, getActorId()};
}
