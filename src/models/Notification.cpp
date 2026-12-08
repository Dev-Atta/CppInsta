#include "models/Notification.h"
#include "core/BinaryIO.h"

Notification::Notification() {
    id = 0;
    recipientId = 0;
    actorId = 0;
    targetId = 0;
    seen = false;
}

void Notification::setBasics(int newId, int newRecipientId, int newActorId, int newTargetId, Time created) {
    id = newId;
    recipientId = newRecipientId;
    actorId = newActorId;
    targetId = newTargetId;
    createdAt = created;
}

int Notification::getId() const {
    return id;
}

int Notification::getRecipientId() const {
    return recipientId;
}

int Notification::getActorId() const {
    return actorId;
}

int Notification::getTargetId() const {
    return targetId;
}

Time Notification::getCreatedAt() const {
    return createdAt;
}

bool Notification::isRead() const {
    return seen;
}

void Notification::markRead() {
    seen = true;
}

void Notification::write(std::ostream& out) const {
    writeInt(out, id);
    writeInt(out, recipientId);
    writeInt(out, actorId);
    writeInt(out, targetId);
    writeLong(out, createdAt.getSeconds());
    writeInt(out, seen);
}

bool Notification::read(std::istream& in) {
    long seconds = 0;
    int seenFlag = 0;
    if (!readInt(in, id) || !readInt(in, recipientId) || !readInt(in, actorId) || !readInt(in, targetId)) {
        return false;
    }
    if (!readLong(in, seconds) || !readInt(in, seenFlag)) {
        return false;
    }
    createdAt = Time(seconds);
    seen = seenFlag != 0;
    return true;
}
