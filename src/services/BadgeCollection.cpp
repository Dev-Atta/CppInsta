#include "services/BadgeCollection.h"
#include "models/FirstPostBadge.h"
#include "models/Streak3Badge.h"
#include "models/Streak7Badge.h"

BadgeCollection::BadgeCollection() {
    badges[0] = new FirstPostBadge();
    badges[1] = new Streak3Badge();
    badges[2] = new Streak7Badge();
}

BadgeCollection::~BadgeCollection() {
    for (int i = 0; i < COUNT; i++) {
        delete badges[i];
    }
}

int BadgeCollection::getCount() const {return COUNT;}

const Badge* BadgeCollection::getAt(int index) const {
    if (index < 0 || index >= COUNT) {
        return nullptr;
    }
    return badges[index];
}

int BadgeCollection::countEarned(const UserStats& stats) const {
    int total = 0;
    for (int i = 0; i < COUNT; i++) {
        if (badges[i]->isEarned(stats)) {total++;}
    }
    return total;
}
