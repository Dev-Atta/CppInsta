#pragma once
#include <string>
#include "models/Badge.h"

//OWNS the three badges and answers which of them a user has earned
class BadgeCollection {
private:
    static const int COUNT = 3;
    Badge* badges[COUNT];

    //private and never written so a collection cannot be copied
    BadgeCollection(const BadgeCollection& other);
    BadgeCollection& operator=(const BadgeCollection& other);
public:
    BadgeCollection();
    ~BadgeCollection();
    int getCount() const;
    const Badge* getAt(int index) const;
    int countEarned(const UserStats& stats) const;
};
