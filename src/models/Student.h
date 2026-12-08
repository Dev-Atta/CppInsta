#pragma once
#include "models/Account.h"
#include "core/RollNumber.h"

class Student : public Account {
private:
    RollNumber roll;
public:
    int getTypeTag() const override;
    std::string getTypeName() const override;
    bool setExtra(const std::string& value) override;
    std::string getExtra() const override;
    void write(std::ostream& out) const override;
    bool read(std::istream& in) override;
};
