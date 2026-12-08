#pragma once

class UserManager;
class PostManager;
class ImageStore;
class Session;
class ScreenManager;
class SocialGraph;
class NotificationManager;
class ActionManager;
class VisibilityRule;
class ChatManager;
class GroupManager;
class SearchEngine;
class BadgeCollection;
class Toast;
class Modal;

// one bundle of pointers so every screen can reach the managers
struct AppContext {
    UserManager* users;
    PostManager* posts;
    ImageStore* images;
    Session* session;
    ScreenManager* screens;
    SocialGraph* graph;
    NotificationManager* notifications;
    ActionManager* actions;
    VisibilityRule* visibility;
    ChatManager* chats;
    GroupManager* groups;
    SearchEngine* search;
    BadgeCollection* badges;
    Toast* toast;
    Modal* modal;
    int requestedTab;
    bool quitRequested;
};
