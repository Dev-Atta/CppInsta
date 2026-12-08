#include "services/PostManager.h"
#include "services/PostFactory.h"
#include "services/FileManager.h"
#include "services/TextFiles.h"
#include "raylib.h"
#include <fstream>

PostManager::PostManager() {
    capacity = 8;
    count = 0;
    posts = new Post*[capacity];
    damaged = false;
    bus = nullptr;
}

PostManager::~PostManager() {
    clear();
    delete[] posts;
}

void PostManager::setBus(EventBus* newBus) {bus = newBus;}

void PostManager::grow() {
    capacity = capacity * 2;
    Post** bigger = new Post*[capacity];
    for (int i = 0; i < count; i++) {
        bigger[i] = posts[i];
    }
    delete[] posts;
    posts = bigger;
}

void PostManager::publish(int type, int actorId, int ownerId, int targetId) const {
    if (bus == nullptr) {
        return;
    }
    Event event = {type, actorId, ownerId, targetId, Time::now()};
    bus->publish(event);
}

int PostManager::nextId() const {
    int biggest = 0;
    for (int i = 0; i < count; i++) {
        if (posts[i]->getId() > biggest) {biggest = posts[i]->getId();}
    }
    return biggest + 1;
}

int PostManager::nextCommentId() const {
    int biggest = 0;
    for (int i = 0; i < count; i++) {
        if (posts[i]->maxCommentId() > biggest) {biggest = posts[i]->maxCommentId();}
    }
    return biggest + 1;
}

//the manager takes over the post and deletes it later
void PostManager::add(Post* post) {
    if (count == capacity) {
        grow();
    }
    posts[count] = post;
    count++;
}

bool PostManager::publishPost(Post* post) {
    add(post);
    if (post->getKindTag() == 5) {publish(EVENT_NOTICE, post->getAuthorId(), 0, post->getId());}
    return save();
}

int PostManager::getCount() const {return count;}

Post* PostManager::getAt(int index) const {
    if (index < 0 || index >= count) {
        return nullptr;
    }
    return posts[index];
}

Post* PostManager::findById(int id) const {
    for (int i = 0; i < count; i++) {
        if (posts[i]->getId() == id) {return posts[i];}
    }
    return nullptr;
}

//insertion sort: each post moves left until it is in the right place
void PostManager::sortPosts(const FeedOrder& order) {
    for (int i = 1; i < count; i++) {
        Post* key = posts[i];
        int j = i - 1;
        while (true) {
            if (j < 0) {
                break;
            }
            if (!order(*key, *posts[j])) {break;}
            posts[j + 1] = posts[j];
            j--;
        }
        posts[j + 1] = key;
    }
}

//only a new like is announced, taking a like back says nothing
bool PostManager::likePost(int postId, int userId) {
    Post* post = findById(postId);
    if (post == nullptr) {
        return false;
    }
    if (post->toggleLike(userId)) {publish(EVENT_LIKE, userId, post->getAuthorId(), postId);}
    save();
    return true;
}

//a reply tells the writer of the parent comment and a top level comment tells the post owner
Comment* PostManager::addComment(int postId, int parentId, int authorId, const std::string& text) {
    Post* post = findById(postId);
    if (post == nullptr) {
        return nullptr;
    }
    Comment* parent = nullptr;
    if (parentId != 0) {
        parent = post->findComment(parentId);
        if (parent == nullptr) {
            return nullptr;
        }
    }
    Comment* comment = new Comment();
    comment->setBasics(nextCommentId(), postId, parentId, authorId, Time::now());
    if (!comment->setText(text)) {
        delete comment;
        return nullptr;
    }
    int ownerId = post->getAuthorId();
    if (parent != nullptr) {
        parent->addReply(comment);
        ownerId = parent->getAuthorId();
    } else {
        post->addComment(comment);
    }
    publish(EVENT_COMMENT, authorId, ownerId, postId);
    save();
    return comment;
}

bool PostManager::toggleCommentLike(int postId, int commentId, int userId) {
    Post* post = findById(postId);
    if (post == nullptr) {
        return false;
    }
    Comment* comment = post->findComment(commentId);
    if (comment == nullptr) {
        return false;
    }
    comment->toggleLike(userId);
    save();
    return true;
}

bool PostManager::deleteComment(int postId, int commentId) {
    Post* post = findById(postId);
    if (post == nullptr || !post->removeComment(commentId)) {return false;}
    save();
    return true;
}

//the comments go with the post because the post owns them
bool PostManager::removePost(int postId) {
    for (int i = 0; i < count; i++) {
        if (posts[i]->getId() != postId) {continue;}
        for (int p = 0; p < posts[i]->getImageCount(); p++) {
            std::string path = "images/posts/" + posts[i]->getImageAt(p);
            if (FileExists(path.c_str())) {FileRemove(path.c_str());}
        }
        delete posts[i];
        for (int j = i; j < count - 1; j++) {
            posts[j] = posts[j + 1];
        }
        count--;
        publish(EVENT_POST_DELETED, 0, 0, postId);
        save();
        return true;
    }
    return false;
}

int PostManager::countByAuthor(int authorId) const {
    int total = 0;
    for (int i = 0; i < count; i++) {
        if (posts[i]->getAuthorId() == authorId && !posts[i]->isHidden() && posts[i]->getGroupId() == 0) {total++;}
    }
    return total;
}

void PostManager::removeByAuthor(int authorId) {
    int i = 0;
    while (i < count) {
        if (posts[i]->getAuthorId() == authorId) {removePost(posts[i]->getId());} else {
            i++;
        }
    }
}

void PostManager::removeByGroup(int groupId) {
    int i = 0;
    while (i < count) {
        if (posts[i]->getGroupId() == groupId) {removePost(posts[i]->getId());} else {
            i++;
        }
    }
}

void PostManager::onEvent(const Event& event) {
    if (event.type != EVENT_ACCOUNT_DELETED) {
        return;
    }
    removeByAuthor(event.actorId);
    for (int i = 0; i < count; i++) {
        posts[i]->purgeUser(event.actorId);
    }
    save();
}

const std::string& PostManager::getLastError() const {return lastError;}

bool PostManager::isDamaged() const {return damaged;}

//writes a comment and then all of its replies one after the other
bool PostManager::writeCommentTree(std::ostream& out, const Comment& comment) const {
    FileManager::writeRecord(out, 1, comment);
    for (int i = 0; i < comment.getReplyCount(); i++) {writeCommentTree(out, *comment.getReply(i));}
    return true;
}

bool PostManager::saveComments() {
    std::string tempPath = FileManager::dataPath("comments.tmp");
    std::ofstream out(tempPath, std::ios::binary);
    if (!out) {
        return false;
    }
    int total = 0;
    for (int i = 0; i < count; i++) {
        total += posts[i]->getCommentCount();
    }
    FileManager::writeHeader(out, total);
    for (int i = 0; i < count; i++) {
        for (int c = 0; c < posts[i]->getTopCommentCount(); c++) {writeCommentTree(out, *posts[i]->getTopComment(c));}
    }
    out.close();
    if (!out) {
        return false;
    }
    FileManager::replaceFile(tempPath, FileManager::dataPath("comments.dat"));
    return true;
}

bool PostManager::save() {
    if (damaged) {
        return false;
    }
    std::string tempPath = FileManager::dataPath("posts.tmp");
    std::ofstream out(tempPath, std::ios::binary);
    if (!out) {
        lastError = "Could not write posts.dat";
        return false;
    }
    FileManager::writeHeader(out, count);
    for (int i = 0; i < count; i++) {
        FileManager::writeRecord(out, posts[i]->getKindTag(), *posts[i]);
    }
    out.close();
    if (!out) {
        lastError = "Could not write posts.dat";
        return false;
    }
    FileManager::replaceFile(tempPath, FileManager::dataPath("posts.dat"));
    if (!saveComments()) {
        lastError = "Could not write comments.dat";
        return false;
    }
    writeTagsIndex(*this);
    return true;
}

//every comment record says which post and which parent it belongs to
bool PostManager::loadComments() {
    std::string path = FileManager::dataPath("comments.dat");
    if (!FileManager::exists(path)) {return true;}
    std::ifstream in(path, std::ios::binary);
    int total = 0;
    bool ok = in && FileManager::readHeader(in, total);
    for (int i = 0; ok && i < total; i++) {
        int tag = 0;
        int size = 0;
        ok = FileManager::readRecordHead(in, tag, size);
        if (!ok) {
            break;
        }
        std::streampos start = in.tellg();
        Comment* comment = new Comment();
        ok = comment->read(in) && FileManager::sizeMatches(in, start, size);
        Post* post = nullptr;
        if (ok) {
            post = findById(comment->getPostId());
        }
        if (post == nullptr) {
            delete comment;
            ok = false;
            break;
        }
        if (comment->getParentId() == 0) {post->addComment(comment);} else {
            Comment* parent = post->findComment(comment->getParentId());
            if (parent == nullptr) {
                delete comment;
                ok = false;
                break;
            }
            parent->addReply(comment);
        }
    }
    return ok;
}

bool PostManager::load() {
    clear();
    std::string path = FileManager::dataPath("posts.dat");
    bool ok = true;
    if (FileManager::exists(path)) {
        std::ifstream in(path, std::ios::binary);
        int total = 0;
        ok = in && FileManager::readHeader(in, total);
        for (int i = 0; ok && i < total; i++) {
            int tag = 0;
            int size = 0;
            ok = FileManager::readRecordHead(in, tag, size);
            if (!ok) {
                break;
            }
            std::streampos start = in.tellg();
            Post* post = PostFactory::create(tag);
            if (post == nullptr) {
                ok = false;
                break;
            }
            add(post);
            ok = post->read(in) && FileManager::sizeMatches(in, start, size);
        }
    }
    if (ok) {
        ok = loadComments();
    }
    if (!ok) {
        clear();
        damaged = true;
        lastError = "posts.dat or comments.dat is damaged";
        return false;
    }
    return true;
}

void PostManager::startEmpty() {
    FileManager::moveAside(FileManager::dataPath("posts.dat"));
    if (FileManager::exists(FileManager::dataPath("comments.dat"))) {FileManager::moveAside(FileManager::dataPath("comments.dat"));}
    clear();
    damaged = false;
}

void PostManager::clear() {
    for (int i = 0; i < count; i++) {
        delete posts[i];
    }
    count = 0;
}
