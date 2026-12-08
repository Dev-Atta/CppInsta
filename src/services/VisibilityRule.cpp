#include "services/VisibilityRule.h"

VisibilityRule::VisibilityRule(const UserManager& userManager, const SocialGraph& socialGraph) : users(userManager), graph(socialGraph) {
}

bool VisibilityRule::canSee(const Account& owner, int viewerId) const {
    if (owner.getId() == viewerId) {return true;}
    if (graph.isBlocked(owner.getId(), viewerId)) {return false;}
    bool approved = graph.isFollowing(viewerId, owner.getId());
    return owner.allowsViewer(approved, false);
}

bool VisibilityRule::canSeePost(const Post& post, int viewerId) const {
    //posts inside a study group are only shown on the group screen
    if (post.getGroupId() != 0) {return false;}
    Account* owner = users.findById(post.getAuthorId());
    if (owner == nullptr) {
        return false;
    }
    return canSee(*owner, viewerId);
}
