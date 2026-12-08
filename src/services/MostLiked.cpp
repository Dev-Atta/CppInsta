#include "services/MostLiked.h"

bool MostLiked::operator()(const Post& a, const Post& b) const {
    if (a.getLikeCount() != b.getLikeCount()) {return a.getLikeCount() > b.getLikeCount();}
    return a.getId() > b.getId();
}
