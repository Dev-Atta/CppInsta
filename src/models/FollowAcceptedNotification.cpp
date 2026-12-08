#include "models/FollowAcceptedNotification.h"

int FollowAcceptedNotification::getKindTag() const {
    return 4;
}

std::string FollowAcceptedNotification::getText(const std::string& actorName) const {
    return actorName + " accepted your follow request";
}

Target FollowAcceptedNotification::getTarget() const {
    return Target{TARGET_PROFILE, getActorId()};
}
