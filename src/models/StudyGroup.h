#pragma once
#include <string>
#include "core/Serializable.h"

enum GroupRole {
    ROLE_MEMBER = 1,
    ROLE_MODERATOR = 2,
    ROLE_OWNER = 3
};

// a study group owns two arrays for member ids and roles so it needs the rule of three
class StudyGroup : public Serializable {
private:
    int id;
    std::string name;
    int* memberIds;
    int* roles;
    int count;
    int capacity;
    void grow();
public:
    static const int MAX_NAME = 30;
    StudyGroup();
    StudyGroup(const StudyGroup& other);
    StudyGroup& operator=(const StudyGroup& other);
    ~StudyGroup() override;
    void setId(int newId);
    int getId() const;
    bool setName(const std::string& newName);
    const std::string& getName() const;

    bool addMember(int userId, int role);
    bool removeMember(int userId);
    bool setRole(int userId, int role);
    bool isMember(int userId) const;
    int getRole(int userId) const;
    int getMemberCount() const;
    int getMemberAt(int index) const;
    int getRoleAt(int index) const;
    int getOwnerId() const;

    // har member post kar sakta hai lekin logon ko sirf owner aur moderator nikal sakte hain
    bool canPost(int userId) const;
    bool canRemove(int actorId, int targetId) const;
    void write(std::ostream& out) const override;
    bool read(std::istream& in) override;
};
