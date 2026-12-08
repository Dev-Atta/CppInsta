#include "models/NoticeNotification.h"

int NoticeNotification::getKindTag() const {
    return 5;
}

std::string NoticeNotification::getText(const std::string& actorName) const {
    return actorName + " posted a notice";
}

Target NoticeNotification::getTarget() const {
    return Target{TARGET_POST, getTargetId()};
}
