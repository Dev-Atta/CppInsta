#include "models/Comment.h"
#include "core/BinaryIO.h"

Comment::Comment() {
    id = 0;
    postId = 0;
    parentId = 0;
    authorId = 0;
    capacity = 2;
    replyCount = 0;
    replies = new Comment*[capacity];
    collapsed = false;
}

Comment::~Comment() {
    for (int i = 0; i < replyCount; i++) {
        delete replies[i];
    }
    delete[] replies;
}

void Comment::grow() {
    capacity = capacity * 2;
    Comment** bigger = new Comment*[capacity];
    for (int i = 0; i < replyCount; i++) {
        bigger[i] = replies[i];
    }
    delete[] replies;
    replies = bigger;
}

void Comment::setBasics(int newId, int newPostId, int newParentId, int newAuthorId, Time created) {
    id = newId;
    postId = newPostId;
    parentId = newParentId;
    authorId = newAuthorId;
    createdAt = created;
}

bool Comment::setText(const std::string& newText) {
    if (newText.empty() || newText.size() > MAX_TEXT) {
        return false;
    }
    text = newText;
    return true;
}

int Comment::getId() const {
    return id;
}

int Comment::getPostId() const {
    return postId;
}

int Comment::getParentId() const {
    return parentId;
}

int Comment::getAuthorId() const {
    return authorId;
}

const std::string& Comment::getText() const {
    return text;
}

Time Comment::getCreatedAt() const {
    return createdAt;
}

bool Comment::isLikedBy(int userId) const {
    return likes.isLikedBy(userId);
}

int Comment::getLikeCount() const {
    return likes.getLikeCount();
}

bool Comment::toggleLike(int userId) {
    return likes.toggle(userId);
}

bool Comment::isCollapsed() const {
    return collapsed;
}

void Comment::toggleCollapsed() {
    collapsed = !collapsed;
}

// ab ye reply is comment ki ownership mein hai
bool Comment::addReply(Comment* reply) {
    if (reply == nullptr) {
        return false;
    }
    if (replyCount == capacity) {
        grow();
    }
    replies[replyCount] = reply;
    replyCount++;
    return true;
}

int Comment::getReplyCount() const {
    return replyCount;
}

Comment* Comment::getReply(int index) const {
    if (index < 0 || index >= replyCount) {
        return nullptr;
    }
    return replies[index];
}

// the same code works at every level because a reply is a comment
Comment* Comment::find(int commentId) {
    if (id == commentId) {
        return this;
    }
    for (int i = 0; i < replyCount; i++) {
        Comment* found = replies[i]->find(commentId);
        if (found != nullptr) {
            return found;
        }
    }
    return nullptr;
}

bool Comment::removeReply(int commentId) {
    for (int i = 0; i < replyCount; i++) {
        if (replies[i]->getId() == commentId) {
            delete replies[i];
            for (int j = i; j < replyCount - 1; j++) {
                replies[j] = replies[j + 1];
            }
            replyCount--;
            return true;
        }
        if (replies[i]->removeReply(commentId)) {
            return true;
        }
    }
    return false;
}

int Comment::countAll() const {
    int total = 1;
    for (int i = 0; i < replyCount; i++) {
        total += replies[i]->countAll();
    }
    return total;
}

int Comment::maxId() const {
    int biggest = id;
    for (int i = 0; i < replyCount; i++) {
        int other = replies[i]->maxId();
        if (other > biggest) {
            biggest = other;
        }
    }
    return biggest;
}

void Comment::purgeUser(int userId) {
    likes.removeUser(userId);
    int i = 0;
    while (i < replyCount) {
        if (replies[i]->getAuthorId() == userId) {
            delete replies[i];
            for (int j = i; j < replyCount - 1; j++) {
                replies[j] = replies[j + 1];
            }
            replyCount--;
        } else {
            replies[i]->purgeUser(userId);
            i++;
        }
    }
}

void Comment::write(std::ostream& out) const {
    writeInt(out, id);
    writeInt(out, postId);
    writeInt(out, parentId);
    writeInt(out, authorId);
    writeString(out, text);
    writeLong(out, createdAt.getSeconds());
    likes.write(out);
}

bool Comment::read(std::istream& in) {
    long seconds = 0;
    if (!readInt(in, id) || !readInt(in, postId) || !readInt(in, parentId) || !readInt(in, authorId)) {
        return false;
    }
    if (!readString(in, text) || !readLong(in, seconds)) {
        return false;
    }
    createdAt = Time(seconds);
    return likes.read(in);
}
