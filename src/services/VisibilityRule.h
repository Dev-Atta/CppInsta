#pragma once
#include "services/UserManager.h"
#include "services/SocialGraph.h"
#include "models/Post.h"

//the one place that decides if someone may see an account and its posts
class VisibilityRule {
private:
    const UserManager& users;
    const SocialGraph& graph;
public:
    VisibilityRule(const UserManager& userManager, const SocialGraph& socialGraph);
    bool canSee(const Account& owner, int viewerId) const;
    bool canSeePost(const Post& post, int viewerId) const;
};
