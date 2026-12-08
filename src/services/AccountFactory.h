#pragma once
#include "models/Account.h"

class AccountFactory {
public:
    //makes the right kind of account from its tag or nullptr for an unknown tag
    static Account* create(int tag);
};
