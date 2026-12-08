#pragma once
#include <ostream>
#include "core/Time.h"

enum EventType {
    EVENT_LIKE = 1,
    EVENT_COMMENT = 2,
    EVENT_FOLLOW = 3,
    EVENT_FOLLOW_REQUEST = 4,
    EVENT_FOLLOW_ACCEPTED = 5,
    EVENT_NOTICE = 6,
    EVENT_POST_DELETED = 7,
    EVENT_ACCOUNT_DELETED = 8,
    EVENT_MESSAGE = 9
};

struct Event {
    int type;  // thing that happened
    int actorId; // who did it
    int targetOwnerId; // who it happened to
    int targetId; // which post or comment it happened to
    Time when;
};

// writes one line of text for the activity log
std::ostream& operator<<(std::ostream& out, const Event& event);
