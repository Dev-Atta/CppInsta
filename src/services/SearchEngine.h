#pragma once
#include <string>
#include "models/Post.h"
#include "services/UserManager.h"
#include "services/PostManager.h"
#include "services/SocialGraph.h"
#include "services/VisibilityRule.h"

//looks through people, captions and tags and only returns what the viewer is allowed to see
class SearchEngine {
private:
    const UserManager& users;
    const PostManager& posts;
    const SocialGraph& graph;
    const VisibilityRule& visibility;
    bool postHasTag(const Post& post, const std::string& tag) const;
public:
    SearchEngine(const UserManager& userManager, const PostManager& postManager, const SocialGraph& socialGraph, const VisibilityRule& rule);

    //blocked people and the practice bot never show up and the search ignores case
    int findPeople(const std::string& query, int viewerId, int* out, int maxOut) const;
    int findPosts(const std::string& query, int viewerId, Post** out, int maxOut) const;

    //tag is tarah likha hota hai: "#fast"
    int findTag(const std::string& tag, int viewerId, Post** out, int maxOut) const;
};
