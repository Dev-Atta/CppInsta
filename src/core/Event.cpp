#include "core/Event.h"

std::ostream& operator<<(std::ostream& out, const Event& event) {
    
    const char* names[] = {"", "LIKE", "COMMENT", "FOLLOW", "FOLLOW_REQUEST", "FOLLOW_ACCEPTED", "NOTICE", "POST_DELETED", "ACCOUNT_DELETED", "MESSAGE"};
    out << event.when.getSeconds() << " " << names[event.type] << " actor=" << event.actorId << " owner=" << event.targetOwnerId << " target=" << event.targetId;
    return out;
}
