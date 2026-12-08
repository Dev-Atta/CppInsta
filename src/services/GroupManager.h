#pragma once
#include <string>
#include "models/StudyGroup.h"
#include "core/EventListener.h"

class PostManager;

//owns every study group and saves them in groups.dat
class GroupManager : public EventListener {
private:
    //OWNS every group in groups[] and deletes them
    StudyGroup** groups;
    int count;
    int capacity;
    bool damaged;
    std::string lastError;
    PostManager* posts;
    void grow();
    void add(StudyGroup* group);
    void removeAt(int index);
    int nextId() const;

    //private and never written so a manager cannot be copied
    GroupManager(const GroupManager& other);
    GroupManager& operator=(const GroupManager& other);
public:
    GroupManager();
    ~GroupManager() override;
    void setPosts(PostManager* postManager);
    int getCount() const;
    StudyGroup* getAt(int index) const;
    StudyGroup* findById(int id) const;

    //creator hi owner hota hai
    StudyGroup* create(const std::string& name, int ownerId);

    //only an owner or a moderator can add people
    bool addMember(int groupId, int actorId, int newUserId);
    bool removeMember(int groupId, int actorId, int targetId);

    //a member leaves on their own but the owner cannot
    bool leave(int groupId, int userId);

    //the owner turns a member into a moderator and back
    bool toggleModerator(int groupId, int actorId, int targetId);
    void onEvent(const Event& event) override;
    const std::string& getLastError() const;
    bool isDamaged() const;
    bool save();
    bool load();
    void startEmpty();
    void clear();
};
