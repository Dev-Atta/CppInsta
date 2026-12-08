#include "services/NotificationFactory.h"
#include "models/LikeNotification.h"
#include "models/CommentNotification.h"
#include "models/FollowNotification.h"
#include "models/FollowAcceptedNotification.h"
#include "models/NoticeNotification.h"

Notification* NotificationFactory::create(int tag) {
    if (tag == 1) {
        return new LikeNotification();
    }
    if (tag == 2) {
        return new CommentNotification();
    }
    if (tag == 3) {
        return new FollowNotification();
    }
    if (tag == 4) {
        return new FollowAcceptedNotification();
    }
    if (tag == 5) {
        return new NoticeNotification();
    }
    return nullptr;
}
