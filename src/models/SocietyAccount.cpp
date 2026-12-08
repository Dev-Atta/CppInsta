#include "models/SocietyAccount.h"
#include "core/BinaryIO.h"

int SocietyAccount::getTypeTag() const {
    return 3;
}

std::string SocietyAccount::getTypeName() const {
    return "Society";
}

bool SocietyAccount::setExtra(const std::string& value) {
    if (value.empty() || value.size() > 60) {
        return false;
    }
    about = value;
    return true;
}

std::string SocietyAccount::getExtra() const {
    return about;
}

bool SocietyAccount::canPostNotice() const {
    return true;
}

bool SocietyAccount::supportsMembers() const {
    return true;
}

bool SocietyAccount::join(int userId) {
    return members.add(userId);
}

bool SocietyAccount::leave(int userId) {
    return members.remove(userId);
}

bool SocietyAccount::isMember(int userId) const {
    return members.contains(userId);
}

int SocietyAccount::getMemberCount() const {
    return members.getCount();
}

void SocietyAccount::write(std::ostream& out) const {
    Account::write(out);
    writeString(out, about);
    members.write(out);
}

bool SocietyAccount::read(std::istream& in) {
    return Account::read(in) && readString(in, about) && members.read(in);
}
