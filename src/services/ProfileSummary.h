#pragma once
#include <ostream>
#include "models/Account.h"

// the numbers shown in an account export so it can be printed with <<
class ProfileSummary {
private:
    // only borrowed because UserManager owns the account
    const Account& account;
    int postCount;
    int followers;
    int following;
public:
    ProfileSummary(const Account& owner, int posts, int followerCount, int followingCount);
    const Account& getAccount() const;
    int getPostCount() const;
    int getFollowers() const;
    int getFollowing() const;
};

std::ostream& operator<<(std::ostream& out, const ProfileSummary& summary);
