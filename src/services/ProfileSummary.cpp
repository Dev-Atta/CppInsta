#include "services/ProfileSummary.h"
#include "services/BadgeCollection.h"
#include "models/UserStats.h"

ProfileSummary::ProfileSummary(const Account& owner, int posts, int followerCount, int followingCount) : account(owner) {
    postCount = posts;
    followers = followerCount;
    following = followingCount;
}

const Account& ProfileSummary::getAccount() const {
    return account;
}

int ProfileSummary::getPostCount() const {
    return postCount;
}

int ProfileSummary::getFollowers() const {
    return followers;
}

int ProfileSummary::getFollowing() const {
    return following;
}

// only the badges the account has earned are listed
std::ostream& operator<<(std::ostream& out, const ProfileSummary& summary) {
    const Account& account = summary.getAccount();
    out << "FASTagram data export\n";
    out << "Username: " << account.getUsername() << "\n";
    out << "Name: " << account.getDisplayName() << "\n";
    out << "Type: " << account.getTypeName() << "\n";
    out << "Bio: " << account.getBio() << "\n";
    out << "Posts: " << summary.getPostCount() << "\n";
    out << "Followers: " << summary.getFollowers() << "\n";
    out << "Following: " << summary.getFollowing() << "\n";
    out << "Posting streak: " << account.getStreak() << "\n";
    out << "Badges:\n";
    UserStats stats = {summary.getPostCount(), account.getStreak()};
    BadgeCollection badges;
    for (int i = 0; i < badges.getCount(); i++) {
        if (badges.getAt(i)->isEarned(stats)) {
            out << "  " << badges.getAt(i)->getName() << "\n";
        }
    }
    return out;
}
