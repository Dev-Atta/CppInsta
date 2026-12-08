#include "models/Relation.h"
#include "core/BinaryIO.h"

Relation::Relation() {
    fromId = 0;
    toId = 0;
    type = REL_FOLLOW;
    status = STATUS_ACCEPTED;
}

Relation::Relation(int from, int to, int relationType, int relationStatus) {
    fromId = from;
    toId = to;
    type = relationType;
    status = relationStatus;
}

int Relation::getFromId() const {
    return fromId;
}

int Relation::getToId() const {
    return toId;
}

int Relation::getType() const {
    return type;
}

int Relation::getStatus() const {
    return status;
}

bool Relation::accept() {
    if (status != STATUS_PENDING) {
        return false;
    }
    status = STATUS_ACCEPTED;
    return true;
}

bool Relation::decline() {
    if (status != STATUS_PENDING) {
        return false;
    }
    status = STATUS_DECLINED;
    return true;
}

void Relation::write(std::ostream& out) const {
    writeInt(out, fromId);
    writeInt(out, toId);
    writeInt(out, type);
    writeInt(out, status);
}

bool Relation::read(std::istream& in) {
    if (!readInt(in, fromId) || !readInt(in, toId) || !readInt(in, type) || !readInt(in, status)) {
        return false;
    }
    return type >= REL_FOLLOW && type <= REL_RESTRICT && status >= STATUS_PENDING && status <= STATUS_DECLINED;
}
