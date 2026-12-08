#pragma once
#include <string>
#include "models/Relation.h"
#include "core/EventBus.h"
#include "core/EventListener.h"

//the wall chart of who follows, blocks, mutes or restricts who
class SocialGraph : public EventListener {
private:
    //OWNS every relation in relations[] and deletes them
    Relation** relations;
    int count;
    int capacity;
    bool damaged;
    std::string lastError;
    EventBus* bus;
    void grow();
    void add(Relation* relation);
    void removeAt(int index);
    int indexOf(int from, int to, int type) const;
    bool toggle(int from, int to, int type);
    void publish(int type, int actorId, int ownerId) const;

    //private and never written so a graph cannot be copied
    SocialGraph(const SocialGraph& other);
    SocialGraph& operator=(const SocialGraph& other);
public:
    SocialGraph();
    ~SocialGraph() override;
    void setBus(EventBus* newBus);

    //follow becomes a request when the other account is private
    bool follow(int from, int to, bool targetIsPrivate);
    bool unfollow(int from, int to);
    bool accept(int from, int to);
    bool decline(int from, int to);
    void acceptAllFor(int ownerId);
    bool block(int by, int target);
    bool unblock(int by, int target);
    bool toggleMute(int by, int target);
    bool toggleRestrict(int by, int target);

    bool isFollowing(int from, int to) const;
    bool hasRequested(int from, int to) const;
    bool hasBlocked(int by, int target) const;

    //true when either one blocked the other
    bool isBlocked(int a, int b) const;
    bool isMuted(int by, int target) const;
    bool isRestricted(int by, int target) const;
    int followerCount(int userId) const;
    int followingCount(int userId) const;
    int getFollowers(int userId, int* out, int maxOut) const;
    int getFollowing(int userId, int* out, int maxOut) const;
    int getRequests(int ownerId, int* out, int maxOut) const;
    int requestCount(int ownerId) const;
    void removeUser(int userId);
    void onEvent(const Event& event) override;

    const std::string& getLastError() const;
    bool isDamaged() const;
    bool save();
    bool load();
    void startEmpty();
    void clear();
};
