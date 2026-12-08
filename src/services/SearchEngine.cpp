#include "services/SearchEngine.h"
#include "core/StringHelper.h"
#include "core/TextParser.h"

SearchEngine::SearchEngine(const UserManager& userManager, const PostManager& postManager, const SocialGraph& socialGraph, const VisibilityRule& rule) : users(userManager), posts(postManager), graph(socialGraph), visibility(rule) {
}

int SearchEngine::findPeople(const std::string& query, int viewerId, int* out, int maxOut) const {
    int total = 0;
    if (query.empty()) {return 0;}
    for (int i = 0; i < users.getCount() && total < maxOut; i++) {
        Account* account = users.getAt(i);
        if (account->getTypeTag() == 5 || account->getId() == viewerId) {continue;}
        if (graph.isBlocked(account->getId(), viewerId)) {continue;}
        if (containsText(account->getUsername(), query) || containsText(account->getDisplayName(), query)) {
            out[total] = account->getId();
            total++;
        }
    }
    return total;
}

int SearchEngine::findPosts(const std::string& query, int viewerId, Post** out, int maxOut) const {
    int total = 0;
    if (query.empty()) {return 0;}
    for (int i = 0; i < posts.getCount() && total < maxOut; i++) {
        Post* post = posts.getAt(i);
        if (post->isHidden() || !visibility.canSeePost(*post, viewerId)) {continue;}
        if (containsText(post->getCaption(), query) || containsText(post->getEditableText(), query)) {
            out[total] = post;
            total++;
        }
    }
    return total;
}

bool SearchEngine::postHasTag(const Post& post, const std::string& tag) const {
    std::string found[TextParser::MAX_FOUND];
    int count = TextParser::findTags(post.getCaption() + " " + post.getEditableText(), found, TextParser::MAX_FOUND);
    for (int i = 0; i < count; i++) {
        if (found[i] == tag) {
            return true;
        }
    }
    return false;
}

int SearchEngine::findTag(const std::string& tag, int viewerId, Post** out, int maxOut) const {
    int total = 0;
    std::string clean = TextParser::cleanToken(tag);
    if (clean.empty()) {return 0;}
    for (int i = 0; i < posts.getCount() && total < maxOut; i++) {
        Post* post = posts.getAt(i);
        if (post->isHidden() || !visibility.canSeePost(*post, viewerId)) {continue;}
        if (postHasTag(*post, clean)) {
            out[total] = post;
            total++;
        }
    }
    return total;
}
