#include "models/Bot.h"

int Bot::getTypeTag() const {
    return 5;
}

std::string Bot::getTypeName() const {
    return "Bot";
}

bool Bot::setExtra(const std::string& value) {
    return true;
}

std::string Bot::getExtra() const {
    return "";
}
