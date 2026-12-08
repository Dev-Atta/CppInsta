#include "models/LikeNotification.h"

int LikeNotification::getKindTag() const {
    return 1;
}

std::string LikeNotification::getText(const std::string& actorName) const {
    return actorName + " liked your post";
}

Target LikeNotification::getTarget() const {
    return Target{TARGET_POST, getTargetId()};
}
