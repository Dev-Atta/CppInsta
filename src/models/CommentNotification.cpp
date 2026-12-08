#include "models/CommentNotification.h"

int CommentNotification::getKindTag() const {
    return 2;
}

std::string CommentNotification::getText(const std::string& actorName) const {
    return actorName + " left a comment for you";
}

Target CommentNotification::getTarget() const {
    return Target{TARGET_POST, getTargetId()};
}
