#include "models/Likeable.h"

bool Likeable::isLikedBy(int userId) const {
    return likedBy.contains(userId);
}

int Likeable::getLikeCount() const {
    return likedBy.getCount();
}

bool Likeable::toggle(int userId) {
    if (likedBy.contains(userId)) {
        likedBy.remove(userId);
        return false;
    }
    likedBy.add(userId);
    return true;
}

void Likeable::removeUser(int userId) {
    likedBy.remove(userId);
}

void Likeable::write(std::ostream& out) const {
    likedBy.write(out);
}

bool Likeable::read(std::istream& in) {
    return likedBy.read(in);
}
