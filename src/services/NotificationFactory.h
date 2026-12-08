#pragma once
#include "models/Notification.h"

class NotificationFactory {
public:
    //makes the right kind of notification from its tag or nullptr for an unknown tag
    static Notification* create(int tag);
};
