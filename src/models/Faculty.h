#pragma once
#include "models/Account.h"

class Faculty : public Account {
private:
    std::string department;
public:
    int getTypeTag() const override;
    std::string getTypeName() const override;
    bool setExtra(const std::string& value) override;
    std::string getExtra() const override;
    bool canPostNotice() const override;
    void write(std::ostream& out) const override;
    bool read(std::istream& in) override;
};
