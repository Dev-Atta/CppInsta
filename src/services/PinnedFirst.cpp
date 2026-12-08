#include "services/PinnedFirst.h"

PinnedFirst::PinnedFirst(const FeedOrder& other) : inner(other) {
}

bool PinnedFirst::operator()(const Post& a, const Post& b) const {
    if (a.isPinned() != b.isPinned()) {return a.isPinned();}
    return inner(a, b);
}
