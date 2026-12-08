#include "services/GroupManager.h"
#include "services/PostManager.h"
#include "services/FileManager.h"
#include <fstream>

GroupManager::GroupManager() {
    capacity = 4;
    count = 0;
    groups = new StudyGroup*[capacity];
    damaged = false;
    posts = nullptr;
}

GroupManager::~GroupManager() {
    clear();
    delete[] groups;
}

void GroupManager::setPosts(PostManager* postManager) {posts = postManager;}

void GroupManager::grow() {
    capacity = capacity * 2;
    StudyGroup** bigger = new StudyGroup*[capacity];
    for (int i = 0; i < count; i++) {
        bigger[i] = groups[i];
    }
    delete[] groups;
    groups = bigger;
}

void GroupManager::add(StudyGroup* group) {
    if (count == capacity) {
        grow();
    }
    groups[count] = group;
    count++;
}

void GroupManager::removeAt(int index) {
    delete groups[index];
    for (int j = index; j < count - 1; j++) {
        groups[j] = groups[j + 1];
    }
    count--;
}

int GroupManager::nextId() const {
    int biggest = 0;
    for (int i = 0; i < count; i++) {
        if (groups[i]->getId() > biggest) {biggest = groups[i]->getId();}
    }
    return biggest + 1;
}

int GroupManager::getCount() const {return count;}

StudyGroup* GroupManager::getAt(int index) const {
    if (index < 0 || index >= count) {
        return nullptr;
    }
    return groups[index];
}

StudyGroup* GroupManager::findById(int id) const {
    for (int i = 0; i < count; i++) {
        if (groups[i]->getId() == id) {return groups[i];}
    }
    return nullptr;
}

StudyGroup* GroupManager::create(const std::string& name, int ownerId) {
    StudyGroup* group = new StudyGroup();
    group->setId(nextId());
    if (!group->setName(name)) {
        lastError = "Group name must be 1-30 characters";
        delete group;
        return nullptr;
    }
    group->addMember(ownerId, ROLE_OWNER);
    add(group);
    save();
    return group;
}

bool GroupManager::addMember(int groupId, int actorId, int newUserId) {
    StudyGroup* group = findById(groupId);
    if (group == nullptr || group->getRole(actorId) < ROLE_MODERATOR) {
        lastError = "Only the owner or a moderator can add people";
        return false;
    }
    if (!group->addMember(newUserId, ROLE_MEMBER)) {
        lastError = "That person is already in the group";
        return false;
    }
    save();
    return true;
}

bool GroupManager::removeMember(int groupId, int actorId, int targetId) {
    StudyGroup* group = findById(groupId);
    if (group == nullptr || !group->canRemove(actorId, targetId)) {
        lastError = "You cannot remove that person";
        return false;
    }
    group->removeMember(targetId);
    save();
    return true;
}

bool GroupManager::leave(int groupId, int userId) {
    StudyGroup* group = findById(groupId);
    if (group == nullptr || group->getRole(userId) == 0 || group->getRole(userId) == ROLE_OWNER) {return false;}
    group->removeMember(userId);
    save();
    return true;
}

bool GroupManager::toggleModerator(int groupId, int actorId, int targetId) {
    StudyGroup* group = findById(groupId);
    if (group == nullptr || group->getRole(actorId) != ROLE_OWNER) {return false;}
    int role = group->getRole(targetId);
    if (role == ROLE_MEMBER) {
        group->setRole(targetId, ROLE_MODERATOR);
    } else if (role == ROLE_MODERATOR) {
        group->setRole(targetId, ROLE_MEMBER);
    } else {
        return false;
    }
    save();
    return true;
}

//a deleted owner takes the group and its posts away and a deleted member just leaves
void GroupManager::onEvent(const Event& event) {
    if (event.type != EVENT_ACCOUNT_DELETED) {
        return;
    }
    int i = 0;
    while (i < count) {
        if (groups[i]->getOwnerId() == event.actorId) {
            if (posts != nullptr) {
                posts->removeByGroup(groups[i]->getId());
            }
            removeAt(i);
        } else {
            groups[i]->removeMember(event.actorId);
            i++;
        }
    }
    save();
}

const std::string& GroupManager::getLastError() const {return lastError;}

bool GroupManager::isDamaged() const {return damaged;}

bool GroupManager::save() {
    if (damaged) {
        return false;
    }
    std::string tempPath = FileManager::dataPath("groups.tmp");
    std::ofstream out(tempPath, std::ios::binary);
    if (!out) {
        lastError = "Could not write groups.dat";
        return false;
    }
    FileManager::writeHeader(out, count);
    for (int i = 0; i < count; i++) {
        FileManager::writeRecord(out, 1, *groups[i]);
    }
    out.close();
    if (!out) {
        lastError = "Could not write groups.dat";
        return false;
    }
    FileManager::replaceFile(tempPath, FileManager::dataPath("groups.dat"));
    return true;
}

bool GroupManager::load() {
    clear();
    std::string path = FileManager::dataPath("groups.dat");
    if (!FileManager::exists(path)) {return true;}
    std::ifstream in(path, std::ios::binary);
    int total = 0;
    bool ok = in && FileManager::readHeader(in, total);
    for (int i = 0; ok && i < total; i++) {
        int tag = 0;
        int size = 0;
        ok = FileManager::readRecordHead(in, tag, size);
        if (!ok) {
            break;
        }
        std::streampos start = in.tellg();
        StudyGroup* group = new StudyGroup();
        add(group);
        ok = group->read(in) && FileManager::sizeMatches(in, start, size);
    }
    if (!ok) {
        clear();
        damaged = true;
        lastError = "groups.dat is damaged";
        return false;
    }
    return true;
}

void GroupManager::startEmpty() {
    FileManager::moveAside(FileManager::dataPath("groups.dat"));
    clear();
    damaged = false;
}

void GroupManager::clear() {
    for (int i = 0; i < count; i++) {
        delete groups[i];
    }
    count = 0;
}
