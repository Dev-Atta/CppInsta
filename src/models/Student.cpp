#include "models/Student.h"
#include "core/BinaryIO.h"

int Student::getTypeTag() const {
    return 1;
}

std::string Student::getTypeName() const {
    return "Student";
}

// roll number wali class format check karti hai
bool Student::setExtra(const std::string& value) {
    return roll.set(value);
}

std::string Student::getExtra() const {
    return roll.get();
}

void Student::write(std::ostream& out) const {
    Account::write(out);
    writeString(out, roll.get());
}

bool Student::read(std::istream& in) {
    std::string text;
    if (!Account::read(in) || !readString(in, text)) {
        return false;
    }
    return roll.set(text);
}
