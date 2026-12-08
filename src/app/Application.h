#pragma once
#include "services/UserManager.h"
#include "services/PostManager.h"
#include "services/SocialGraph.h"
#include "services/NotificationManager.h"
#include "services/ActivityLogger.h"
#include "services/ActionManager.h"
#include "services/VisibilityRule.h"
#include "services/ImageStore.h"
#include "services/ChatManager.h"
#include "services/GroupManager.h"
#include "services/SearchEngine.h"
#include "services/BadgeCollection.h"
#include "ui/widgets/Toast.h"
#include "ui/widgets/Modal.h"
#include "core/EventBus.h"
#include "core/Session.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/AppContext.h"

class Application {
private:
    UserManager users;
    PostManager posts;
    SocialGraph graph;
    NotificationManager notifications;
    ChatManager chats;
    GroupManager groups;
    BadgeCollection badges;
    ActivityLogger logger;
    EventBus bus;
    ImageStore images;
    Session session;
    ScreenManager screens;
    ActionManager actions;
    VisibilityRule visibility;
    SearchEngine search;
    Toast toast;
    Modal modal;
    AppContext context;
    bool showLayout;
    void drawOverlay() const;
public:
    Application();
    void run();
};
