#pragma once
#include "models/Notification.h"

class CommentNotification : public Notification {
public:
    int getKindTag() const override;
    std::string getText(const std::string& actorName) const override;
    Target getTarget() const override;
};
