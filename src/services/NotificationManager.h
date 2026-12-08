#pragma once
#include <string>
#include "core/EventListener.h"
#include "models/Notification.h"
#include "services/UserManager.h"
#include "services/SocialGraph.h"

//listens to the event bus and turns events into notifications
class NotificationManager : public EventListener {
private:
    //OWNS every notification in items[] and deletes them
    Notification** items;
    int count;
    int capacity;
    bool damaged;
    std::string lastError;
    const UserManager* users;
    const SocialGraph* graph;
    void grow();
    void add(int tag, int recipientId, int actorId, int targetId);
    void removeAt(int index);
    int nextId() const;

    //private and never written so a manager cannot be copied
    NotificationManager(const NotificationManager& other);
    NotificationManager& operator=(const NotificationManager& other);
public:
    NotificationManager();
    ~NotificationManager() override;
    void setSources(const UserManager* userManager, const SocialGraph* socialGraph);
    void onEvent(const Event& event) override;
    int countFor(int userId) const;
    int unreadFor(int userId) const;

    //index 0 par latest notification hoti hai
    Notification* getFor(int userId, int index) const;
    void markRead(Notification* notification);
    void markAllRead(int userId);
    void clearFor(int userId);
    void removeForPost(int postId);
    void removeForUser(int userId);
    const std::string& getLastError() const;
    bool isDamaged() const;
    bool save();
    bool load();
    void startEmpty();
    void clear();
};
