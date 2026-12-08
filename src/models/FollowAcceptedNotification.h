#pragma once
#include "models/Notification.h"

class FollowAcceptedNotification : public Notification {
public:
    int getKindTag() const override;
    std::string getText(const std::string& actorName) const override;
    Target getTarget() const override;
};
