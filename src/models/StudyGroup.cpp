#include "models/StudyGroup.h"
#include "core/BinaryIO.h"

StudyGroup::StudyGroup() {
    id = 0;
    capacity = 4;
    count = 0;
    memberIds = new int[capacity];
    roles = new int[capacity];
}

StudyGroup::StudyGroup(const StudyGroup& other) {
    id = other.id;
    name = other.name;
    capacity = other.capacity;
    count = other.count;
    memberIds = new int[capacity];
    roles = new int[capacity];
    for (int i = 0; i < count; i++) {
        memberIds[i] = other.memberIds[i];
        roles[i] = other.roles[i];
    }
}

StudyGroup& StudyGroup::operator=(const StudyGroup& other) {
    if (this == &other) {
        return *this;
    }
    delete[] memberIds;
    delete[] roles;
    id = other.id;
    name = other.name;
    capacity = other.capacity;
    count = other.count;
    memberIds = new int[capacity];
    roles = new int[capacity];
    for (int i = 0; i < count; i++) {
        memberIds[i] = other.memberIds[i];
        roles[i] = other.roles[i];
    }
    return *this;
}

StudyGroup::~StudyGroup() {
    delete[] memberIds;
    delete[] roles;
}

void StudyGroup::grow() {
    capacity = capacity * 2;
    int* biggerIds = new int[capacity];
    int* biggerRoles = new int[capacity];
    for (int i = 0; i < count; i++) {
        biggerIds[i] = memberIds[i];
        biggerRoles[i] = roles[i];
    }
    delete[] memberIds;
    delete[] roles;
    memberIds = biggerIds;
    roles = biggerRoles;
}

void StudyGroup::setId(int newId) {
    id = newId;
}

int StudyGroup::getId() const {
    return id;
}

bool StudyGroup::setName(const std::string& newName) {
    if (newName.empty() || newName.size() > MAX_NAME) {
        return false;
    }
    name = newName;
    return true;
}

const std::string& StudyGroup::getName() const {
    return name;
}

bool StudyGroup::addMember(int userId, int role) {
    if (isMember(userId) || role < ROLE_MEMBER || role > ROLE_OWNER) {
        return false;
    }
    if (count == capacity) {
        grow();
    }
    memberIds[count] = userId;
    roles[count] = role;
    count++;
    return true;
}

bool StudyGroup::removeMember(int userId) {
    for (int i = 0; i < count; i++) {
        if (memberIds[i] == userId) {
            for (int j = i; j < count - 1; j++) {
                memberIds[j] = memberIds[j + 1];
                roles[j] = roles[j + 1];
            }
            count--;
            return true;
        }
    }
    return false;
}

bool StudyGroup::setRole(int userId, int role) {
    for (int i = 0; i < count; i++) {
        if (memberIds[i] == userId) {
            roles[i] = role;
            return true;
        }
    }
    return false;
}

bool StudyGroup::isMember(int userId) const {
    return getRole(userId) != 0;
}

// 0 means the user is not in the group
int StudyGroup::getRole(int userId) const {
    for (int i = 0; i < count; i++) {
        if (memberIds[i] == userId) {
            return roles[i];
        }
    }
    return 0;
}

int StudyGroup::getMemberCount() const {
    return count;
}

int StudyGroup::getMemberAt(int index) const {
    if (index < 0 || index >= count) {
        return 0;
    }
    return memberIds[index];
}

int StudyGroup::getRoleAt(int index) const {
    if (index < 0 || index >= count) {
        return 0;
    }
    return roles[index];
}

int StudyGroup::getOwnerId() const {
    for (int i = 0; i < count; i++) {
        if (roles[i] == ROLE_OWNER) {
            return memberIds[i];
        }
    }
    return 0;
}

bool StudyGroup::canPost(int userId) const {
    return isMember(userId);
}

// owner kisi ko bhi nikal sakta hai aur moderator sirf simple members ko
bool StudyGroup::canRemove(int actorId, int targetId) const {
    int actorRole = getRole(actorId);
    int targetRole = getRole(targetId);
    if (targetRole == 0 || actorId == targetId || targetRole == ROLE_OWNER) {
        return false;
    }
    if (actorRole == ROLE_OWNER) {
        return true;
    }
    return actorRole == ROLE_MODERATOR && targetRole == ROLE_MEMBER;
}

void StudyGroup::write(std::ostream& out) const {
    writeInt(out, id);
    writeString(out, name);
    writeInt(out, count);
    for (int i = 0; i < count; i++) {
        writeInt(out, memberIds[i]);
        writeInt(out, roles[i]);
    }
}

bool StudyGroup::read(std::istream& in) {
    int total = 0;
    if (!readInt(in, id) || !readString(in, name) || !readInt(in, total) || total < 0 || total > 100000) {
        return false;
    }
    count = 0;
    for (int i = 0; i < total; i++) {
        int userId = 0;
        int role = 0;
        if (!readInt(in, userId) || !readInt(in, role)) {
            return false;
        }
        addMember(userId, role);
    }
    return true;
}
