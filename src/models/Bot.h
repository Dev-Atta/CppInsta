#pragma once
#include "models/Account.h"

// the practice partner that answers chat messages so chats can be tried without a second person
class Bot : public Account {
public:
    int getTypeTag() const override;
    std::string getTypeName() const override;
    bool setExtra(const std::string& value) override;
    std::string getExtra() const override;
};
