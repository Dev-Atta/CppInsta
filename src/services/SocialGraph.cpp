#include "services/SocialGraph.h"
#include "services/FileManager.h"
#include <fstream>

SocialGraph::SocialGraph() {
    capacity = 8;
    count = 0;
    relations = new Relation*[capacity];
    damaged = false;
    bus = nullptr;
}

SocialGraph::~SocialGraph() {
    clear();
    delete[] relations;
}

void SocialGraph::setBus(EventBus* newBus) {bus = newBus;}

void SocialGraph::grow() {
    capacity = capacity * 2;
    Relation** bigger = new Relation*[capacity];
    for (int i = 0; i < count; i++) {
        bigger[i] = relations[i];
    }
    delete[] relations;
    relations = bigger;
}

void SocialGraph::add(Relation* relation) {
    if (count == capacity) {
        grow();
    }
    relations[count] = relation;
    count++;
}

void SocialGraph::removeAt(int index) {
    delete relations[index];
    for (int i = index; i < count - 1; i++) {
        relations[i] = relations[i + 1];
    }
    count--;
}

//relation ki position ya -1
int SocialGraph::indexOf(int from, int to, int type) const {
    for (int i = 0; i < count; i++) {
        if (relations[i]->getFromId() == from && relations[i]->getToId() == to && relations[i]->getType() == type) {return i;}
    }
    return -1;
}

void SocialGraph::publish(int type, int actorId, int ownerId) const {
    if (bus == nullptr) {
        return;
    }
    Event event = {type, actorId, ownerId, 0, Time::now()};
    bus->publish(event);
}

bool SocialGraph::follow(int from, int to, bool targetIsPrivate) {
    if (from == to || isBlocked(from, to) || indexOf(from, to, REL_FOLLOW) != -1) {return false;}
    if (targetIsPrivate) {
        add(new Relation(from, to, REL_FOLLOW, STATUS_PENDING));
        publish(EVENT_FOLLOW_REQUEST, from, to);
    } else {
        add(new Relation(from, to, REL_FOLLOW, STATUS_ACCEPTED));
        publish(EVENT_FOLLOW, from, to);
    }
    save();
    return true;
}

//also cancels a request that is still waiting
bool SocialGraph::unfollow(int from, int to) {
    int index = indexOf(from, to, REL_FOLLOW);
    if (index == -1) {
        return false;
    }
    removeAt(index);
    save();
    return true;
}

bool SocialGraph::accept(int from, int to) {
    int index = indexOf(from, to, REL_FOLLOW);
    if (index == -1 || !relations[index]->accept()) {return false;}
    publish(EVENT_FOLLOW_ACCEPTED, to, from);
    save();
    return true;
}

//a declined request is simply removed so it can be sent again
bool SocialGraph::decline(int from, int to) {
    int index = indexOf(from, to, REL_FOLLOW);
    if (index == -1 || !relations[index]->decline()) {return false;}
    removeAt(index);
    save();
    return true;
}

void SocialGraph::acceptAllFor(int ownerId) {
    for (int i = 0; i < count; i++) {
        if (relations[i]->getType() == REL_FOLLOW && relations[i]->getToId() == ownerId) {
            if (relations[i]->accept()) {publish(EVENT_FOLLOW_ACCEPTED, ownerId, relations[i]->getFromId());}
        }
    }
    save();
}

//blocking also ends any follow between the two in both directions
bool SocialGraph::block(int by, int target) {
    if (by == target || indexOf(by, target, REL_BLOCK) != -1) {return false;}
    int index = indexOf(by, target, REL_FOLLOW);
    if (index != -1) {
        removeAt(index);
    }
    index = indexOf(target, by, REL_FOLLOW);
    if (index != -1) {
        removeAt(index);
    }
    add(new Relation(by, target, REL_BLOCK, STATUS_ACCEPTED));
    save();
    return true;
}

bool SocialGraph::unblock(int by, int target) {
    int index = indexOf(by, target, REL_BLOCK);
    if (index == -1) {
        return false;
    }
    removeAt(index);
    save();
    return true;
}

//adds the relation if it is missing or removes it if it is there and returns the new state
bool SocialGraph::toggle(int from, int to, int type) {
    int index = indexOf(from, to, type);
    bool nowOn = index == -1;
    if (nowOn) {
        add(new Relation(from, to, type, STATUS_ACCEPTED));
    } else {
        removeAt(index);
    }
    save();
    return nowOn;
}

bool SocialGraph::toggleMute(int by, int target) {return toggle(by, target, REL_MUTE);}

bool SocialGraph::toggleRestrict(int by, int target) {return toggle(by, target, REL_RESTRICT);}

bool SocialGraph::isFollowing(int from, int to) const {
    int index = indexOf(from, to, REL_FOLLOW);
    return index != -1 && relations[index]->getStatus() == STATUS_ACCEPTED;
}

bool SocialGraph::hasRequested(int from, int to) const {
    int index = indexOf(from, to, REL_FOLLOW);
    return index != -1 && relations[index]->getStatus() == STATUS_PENDING;
}

bool SocialGraph::hasBlocked(int by, int target) const {return indexOf(by, target, REL_BLOCK) != -1;}

bool SocialGraph::isBlocked(int a, int b) const {return hasBlocked(a, b) || hasBlocked(b, a);}

bool SocialGraph::isMuted(int by, int target) const {return indexOf(by, target, REL_MUTE) != -1;}

bool SocialGraph::isRestricted(int by, int target) const {return indexOf(by, target, REL_RESTRICT) != -1;}

int SocialGraph::followerCount(int userId) const {
    int total = 0;
    for (int i = 0; i < count; i++) {
        if (relations[i]->getType() == REL_FOLLOW && relations[i]->getToId() == userId && relations[i]->getStatus() == STATUS_ACCEPTED) {total++;}
    }
    return total;
}

int SocialGraph::followingCount(int userId) const {
    int total = 0;
    for (int i = 0; i < count; i++) {
        if (relations[i]->getType() == REL_FOLLOW && relations[i]->getFromId() == userId && relations[i]->getStatus() == STATUS_ACCEPTED) {total++;}
    }
    return total;
}

//fills out[] with ids and returns how many were found
int SocialGraph::getFollowers(int userId, int* out, int maxOut) const {
    int found = 0;
    for (int i = 0; i < count && found < maxOut; i++) {
        if (relations[i]->getType() == REL_FOLLOW && relations[i]->getToId() == userId && relations[i]->getStatus() == STATUS_ACCEPTED) {
            out[found] = relations[i]->getFromId();
            found++;
        }
    }
    return found;
}

int SocialGraph::getFollowing(int userId, int* out, int maxOut) const {
    int found = 0;
    for (int i = 0; i < count && found < maxOut; i++) {
        if (relations[i]->getType() == REL_FOLLOW && relations[i]->getFromId() == userId && relations[i]->getStatus() == STATUS_ACCEPTED) {
            out[found] = relations[i]->getToId();
            found++;
        }
    }
    return found;
}

int SocialGraph::getRequests(int ownerId, int* out, int maxOut) const {
    int found = 0;
    for (int i = 0; i < count && found < maxOut; i++) {
        if (relations[i]->getType() == REL_FOLLOW && relations[i]->getToId() == ownerId && relations[i]->getStatus() == STATUS_PENDING) {
            out[found] = relations[i]->getFromId();
            found++;
        }
    }
    return found;
}

int SocialGraph::requestCount(int ownerId) const {
    int total = 0;
    for (int i = 0; i < count; i++) {
        if (relations[i]->getType() == REL_FOLLOW && relations[i]->getToId() == ownerId && relations[i]->getStatus() == STATUS_PENDING) {total++;}
    }
    return total;
}

//account delete ho to yahan use hota hai
void SocialGraph::removeUser(int userId) {
    int i = 0;
    while (i < count) {
        if (relations[i]->getFromId() == userId || relations[i]->getToId() == userId) {removeAt(i);} else {
            i++;
        }
    }
    save();
}

//an account that is deleted loses all of its relations
void SocialGraph::onEvent(const Event& event) {
    if (event.type == EVENT_ACCOUNT_DELETED) {
        removeUser(event.actorId);
    }
}

const std::string& SocialGraph::getLastError() const {return lastError;}

bool SocialGraph::isDamaged() const {return damaged;}

bool SocialGraph::save() {
    if (damaged) {
        return false;
    }
    std::string tempPath = FileManager::dataPath("relations.tmp");
    std::ofstream out(tempPath, std::ios::binary);
    if (!out) {
        lastError = "Could not write relations.dat";
        return false;
    }
    FileManager::writeHeader(out, count);
    for (int i = 0; i < count; i++) {
        FileManager::writeRecord(out, relations[i]->getType(), *relations[i]);
    }
    out.close();
    if (!out) {
        lastError = "Could not write relations.dat";
        return false;
    }
    FileManager::replaceFile(tempPath, FileManager::dataPath("relations.dat"));
    return true;
}

bool SocialGraph::load() {
    clear();
    std::string path = FileManager::dataPath("relations.dat");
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
        Relation* relation = new Relation();
        add(relation);
        ok = relation->read(in) && FileManager::sizeMatches(in, start, size);
    }
    if (!ok) {
        clear();
        damaged = true;
        lastError = "relations.dat is damaged";
        return false;
    }
    return true;
}

void SocialGraph::startEmpty() {
    FileManager::moveAside(FileManager::dataPath("relations.dat"));
    clear();
    damaged = false;
}

void SocialGraph::clear() {
    for (int i = 0; i < count; i++) {
        delete relations[i];
    }
    count = 0;
}
