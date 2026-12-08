#pragma once
#include "models/Account.h"

class Admin : public Account {
public:
    int getTypeTag() const override;
    std::string getTypeName() const override;
    bool setExtra(const std::string& value) override;
    std::string getExtra() const override;
    bool canPostNotice() const override;
    bool canDeleteAnyPost() const override;
};
