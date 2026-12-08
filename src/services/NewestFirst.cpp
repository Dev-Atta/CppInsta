#include "services/NewestFirst.h"

bool NewestFirst::operator()(const Post& a, const Post& b) const {
    if (a.getCreatedAt() < b.getCreatedAt()) {return false;}
    if (b.getCreatedAt() < a.getCreatedAt()) {return true;}
    return a.getId() > b.getId();
}
