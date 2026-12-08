#include "models/Account.h"
#include "core/BinaryIO.h"

Account::Account() {
    id = 0;
    passwordHash = 0;
    privateAccount = false;
    lastPostDay = -1;
    streak = 0;
}

void Account::setBasics(int newId, const std::string& newUsername, const std::string& newDisplayName, int newHash, Time created) {
    id = newId;
    username = newUsername;
    displayName = newDisplayName;
    passwordHash = newHash;
    createdAt = created;
}

int Account::getId() const {
    return id;
}

const std::string& Account::getUsername() const {
    return username;
}

const std::string& Account::getDisplayName() const {
    return displayName;
}

int Account::getPasswordHash() const {
    return passwordHash;
}

Time Account::getCreatedAt() const {
    return createdAt;
}

bool Account::checkPassword(const std::string& password) const {
    return hashPassword(password) == passwordHash;
}

// simple hash taake asal password kabhi save na ho
int Account::hashPassword(const std::string& password) {
    int hash = 7;
    for (size_t i = 0; i < password.size(); i++) {
        hash = (hash * 31 + password[i]) % 50000017;
    }
    return hash;
}

bool Account::canPostNotice() const {
    return false;
}

bool Account::canDeleteAnyPost() const {
    return false;
}

bool Account::isPrivate() const {
    return privateAccount;
}

void Account::setPrivate(bool value) {
    privateAccount = value;
}

const std::string& Account::getBio() const {
    return bio;
}

bool Account::setBio(const std::string& text) {
    if (text.size() > 100) {
        return false;
    }
    bio = text;
    return true;
}

bool Account::setDisplayName(const std::string& name) {
    bool blank = true;
    for (size_t i = 0; i < name.size(); i++) {
        if (name[i] != ' ') {
            blank = false;
        }
    }
    if (blank || name.size() > 30) {
        return false;
    }
    displayName = name;
    return true;
}

int Account::getStreak() const {
    return streak;
}

// a day is 86400 seconds so the same day changes nothing the next day adds one and a gap starts again
void Account::recordPost(Time when) {
    int day = (int)(when.getSeconds() / 86400);
    if (day == lastPostDay) {
        return;
    }
    if (day == lastPostDay + 1) {
        streak++;
    } else {
        streak = 1;
    }
    lastPostDay = day;
}

bool Account::supportsMembers() const {
    return false;
}

bool Account::join(int userId) {
    return false;
}

bool Account::leave(int userId) {
    return false;
}

bool Account::isMember(int userId) const {
    return false;
}

int Account::getMemberCount() const {
    return 0;
}

bool Account::allowsViewer(bool approvedFollower, bool blocked) const {
    if (blocked) {
        return false;
    }
    return !privateAccount || approvedFollower;
}

void Account::write(std::ostream& out) const {
    writeInt(out, id);
    writeString(out, username);
    writeString(out, displayName);
    writeInt(out, passwordHash);
    writeLong(out, createdAt.getSeconds());
    writeInt(out, privateAccount);
    writeString(out, bio);
    writeInt(out, lastPostDay);
    writeInt(out, streak);
}

bool Account::read(std::istream& in) {
    long seconds = 0;
    if (!readInt(in, id) || !readString(in, username) || !readString(in, displayName)) {
        return false;
    }
    int privateFlag = 0;
    if (!readInt(in, passwordHash) || !readLong(in, seconds) || !readInt(in, privateFlag) || !readString(in, bio)) {
        return false;
    }
    if (!readInt(in, lastPostDay) || !readInt(in, streak)) {
        return false;
    }
    createdAt = Time(seconds);
    privateAccount = privateFlag != 0;
    return true;
}

std::ostream& operator<<(std::ostream& out, const Account& account) {
    out << account.getId() << " " << account.getUsername() << " " << account.getTypeName();
    return out;
}
