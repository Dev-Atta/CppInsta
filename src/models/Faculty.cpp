#include "models/Faculty.h"
#include "core/BinaryIO.h"

int Faculty::getTypeTag() const {
    return 2;
}

std::string Faculty::getTypeName() const {
    return "Faculty";
}

bool Faculty::setExtra(const std::string& value) {
    if (value.empty() || value.size() > 40) {
        return false;
    }
    department = value;
    return true;
}

std::string Faculty::getExtra() const {
    return department;
}

bool Faculty::canPostNotice() const {
    return true;
}

void Faculty::write(std::ostream& out) const {
    Account::write(out);
    writeString(out, department);
}

bool Faculty::read(std::istream& in) {
    return Account::read(in) && readString(in, department);
}
