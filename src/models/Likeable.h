#pragma once
#include "core/IdList.h"

// a post has a likeable which is composition
class Likeable {
private:
    IdList likedBy;
public:
    bool isLikedBy(int userId) const;
    int getLikeCount() const;

    // toggle ke baad user ne like kiya hua ho to true deta hai
    bool toggle(int userId);
    void removeUser(int userId);
    void write(std::ostream& out) const;
    bool read(std::istream& in);
};
