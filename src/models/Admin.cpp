#include "models/Admin.h"

int Admin::getTypeTag() const {
    return 4;
}

std::string Admin::getTypeName() const {
    return "Admin";
}

bool Admin::setExtra(const std::string& value) {
    return true;
}

std::string Admin::getExtra() const {
    return "";
}

bool Admin::canPostNotice() const {
    return true;
}

bool Admin::canDeleteAnyPost() const {
    return true;
}
