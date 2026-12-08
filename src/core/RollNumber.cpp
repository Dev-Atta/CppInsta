#include "core/RollNumber.h"

static bool isDigit(char c) {
    return c >= '0' && c <= '9';
}
  // check if the roll number is valid
bool RollNumber::isValid(const std::string& s) {
    if (s.size() != 8) {
        return false;
    }
    if (!isDigit(s[0]) || !isDigit(s[1])) {
        return false;
    }
    if (s[2] != 'i' && s[2] != 'I') {
        return false;
    }
    if (s[3] != '-') {
        return false;
    }
    for (int i = 4; i < 8; i++) {
        if (!isDigit(s[i])) {
            return false;
        }
    }
    return true;
}

bool RollNumber::set(const std::string& s) {    // set the roll number if it is valid
    if (!isValid(s)) {
        return false;
    }
    value = s;
    return true;
}

const std::string& RollNumber::get() const {    
    return value;
}