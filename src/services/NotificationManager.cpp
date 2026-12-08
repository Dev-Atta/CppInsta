#include "services/NotificationManager.h"
#include "services/NotificationFactory.h"
#include "services/FileManager.h"
#include <fstream>

NotificationManager::NotificationManager() {
    capacity = 8;
    count = 0;
    items = new Notification*[capacity];
    damaged = false;
    users = nullptr;
    graph = nullptr;
}

NotificationManager::~NotificationManager() {
    clear();
    delete[] items;
}

void NotificationManager::setSources(const UserManager* userManager, const SocialGraph* socialGraph) {
    users = userManager;
    graph = socialGraph;
}

void NotificationManager::grow() {
    capacity = capacity * 2;
    Notification** bigger = new Notification*[capacity];
    for (int i = 0; i < count; i++) {
        bigger[i] = items[i];
    }
    delete[] items;
    items = bigger;
}

int NotificationManager::nextId() const {
    int biggest = 0;
    for (int i = 0; i < count; i++) {
        if (items[i]->getId() > biggest) {biggest = items[i]->getId();}
    }
    return biggest + 1;
}

//nobody is notified about their own actions or by someone they blocked
void NotificationManager::add(int tag, int recipientId, int actorId, int targetId) {
    if (recipientId == actorId || graph->isBlocked(recipientId, actorId)) {return;}
    Notification* notification = NotificationFactory::create(tag);
    if (notification == nullptr) {
        return;
    }
    notification->setBasics(nextId(), recipientId, actorId, targetId, Time::now());
    if (count == capacity) {
        grow();
    }
    items[count] = notification;
    count++;
}

void NotificationManager::removeAt(int index) {
    delete items[index];
    for (int i = index; i < count - 1; i++) {
        items[i] = items[i + 1];
    }
    count--;
}

void NotificationManager::onEvent(const Event& event) {
    if (event.type == EVENT_LIKE) {
        add(1, event.targetOwnerId, event.actorId, event.targetId);
    } else if (event.type == EVENT_COMMENT) {
        add(2, event.targetOwnerId, event.actorId, event.targetId);
    } else if (event.type == EVENT_FOLLOW) {
        add(3, event.targetOwnerId, event.actorId, 0);
    } else if (event.type == EVENT_FOLLOW_ACCEPTED) {
        add(4, event.targetOwnerId, event.actorId, 0);
    } else if (event.type == EVENT_NOTICE) {
        //one notification for every user
        for (int i = 0; i < users->getCount(); i++) {
            //the practice bot never logs in so it gets no notifications
            if (users->getAt(i)->getTypeTag() != 5) {add(5, users->getAt(i)->getId(), event.actorId, event.targetId);}
        }
    } else if (event.type == EVENT_POST_DELETED) {
        removeForPost(event.targetId);
        return;
    } else if (event.type == EVENT_ACCOUNT_DELETED) {
        removeForUser(event.actorId);
        return;
    } else {
        return;
    }
    save();
}

int NotificationManager::countFor(int userId) const {
    int total = 0;
    for (int i = 0; i < count; i++) {
        if (items[i]->getRecipientId() == userId) {total++;}
    }
    return total;
}

int NotificationManager::unreadFor(int userId) const {
    int total = 0;
    for (int i = 0; i < count; i++) {
        if (items[i]->getRecipientId() == userId && !items[i]->isRead()) {total++;}
    }
    return total;
}

Notification* NotificationManager::getFor(int userId, int index) const {
    int seen = 0;
    for (int i = count - 1; i >= 0; i--) {
        if (items[i]->getRecipientId() == userId) {
            if (seen == index) {
                return items[i];
            }
            seen++;
        }
    }
    return nullptr;
}

void NotificationManager::markRead(Notification* notification) {
    notification->markRead();
    save();
}

void NotificationManager::markAllRead(int userId) {
    for (int i = 0; i < count; i++) {
        if (items[i]->getRecipientId() == userId) {items[i]->markRead();}
    }
    save();
}

void NotificationManager::clearFor(int userId) {
    int i = 0;
    while (i < count) {
        if (items[i]->getRecipientId() == userId) {removeAt(i);} else {
            i++;
        }
    }
    save();
}

void NotificationManager::removeForPost(int postId) {
    int i = 0;
    while (i < count) {
        Target target = items[i]->getTarget();
        if (target.kind == TARGET_POST && target.id == postId) {
            removeAt(i);
        } else {
            i++;
        }
    }
    save();
}

void NotificationManager::removeForUser(int userId) {
    int i = 0;
    while (i < count) {
        if (items[i]->getRecipientId() == userId || items[i]->getActorId() == userId) {removeAt(i);} else {
            i++;
        }
    }
    save();
}

const std::string& NotificationManager::getLastError() const {return lastError;}

bool NotificationManager::isDamaged() const {return damaged;}

bool NotificationManager::save() {
    if (damaged) {
        return false;
    }
    std::string tempPath = FileManager::dataPath("notifications.tmp");
    std::ofstream out(tempPath, std::ios::binary);
    if (!out) {
        lastError = "Could not write notifications.dat";
        return false;
    }
    FileManager::writeHeader(out, count);
    for (int i = 0; i < count; i++) {
        FileManager::writeRecord(out, items[i]->getKindTag(), *items[i]);
    }
    out.close();
    if (!out) {
        lastError = "Could not write notifications.dat";
        return false;
    }
    FileManager::replaceFile(tempPath, FileManager::dataPath("notifications.dat"));
    return true;
}

bool NotificationManager::load() {
    clear();
    std::string path = FileManager::dataPath("notifications.dat");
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
        Notification* notification = NotificationFactory::create(tag);
        if (notification == nullptr) {
            ok = false;
            break;
        }
        if (count == capacity) {
            grow();
        }
        items[count] = notification;
        count++;
        ok = notification->read(in) && FileManager::sizeMatches(in, start, size);
    }
    if (!ok) {
        clear();
        damaged = true;
        lastError = "notifications.dat is damaged";
        return false;
    }
    return true;
}

void NotificationManager::startEmpty() {
    FileManager::moveAside(FileManager::dataPath("notifications.dat"));
    clear();
    damaged = false;
}

void NotificationManager::clear() {
    for (int i = 0; i < count; i++) {
        delete items[i];
    }
    count = 0;
}
