#pragma once
#include <string>
#include "models/UserStats.h"

// abstract hai har badge khud decide karta hai ke kab milega
class Badge {
public:
    virtual ~Badge() {}
    virtual std::string getName() const = 0;
    virtual bool isEarned(const UserStats& stats) const = 0;
};
