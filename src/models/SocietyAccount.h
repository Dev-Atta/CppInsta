#pragma once
#include "models/Account.h"
#include "core/IdList.h"

class SocietyAccount : public Account {
private:
    std::string about;
    IdList members;
public:
    int getTypeTag() const override;
    std::string getTypeName() const override;
    bool setExtra(const std::string& value) override;
    std::string getExtra() const override;
    bool canPostNotice() const override;
    bool supportsMembers() const override;
    bool join(int userId) override;
    bool leave(int userId) override;
    bool isMember(int userId) const override;
    int getMemberCount() const override;
    void write(std::ostream& out) const override;
    bool read(std::istream& in) override;
};
