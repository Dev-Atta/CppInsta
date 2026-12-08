#pragma once
#include <string>
#include "core/Serializable.h"
#include "core/Time.h"
#include "models/Likeable.h"

// comment apne replies own karta hai aur har reply bhi ek comment hi hai
class Comment : public Serializable {
private:
    int id;
    int postId;
    int parentId;
    int authorId;
    std::string text;
    Time createdAt;
    Likeable likes;

    // owns every reply in the replies array and deletes them
    Comment** replies;
    int replyCount;
    int capacity;
    bool collapsed;
    void grow();

    // private hai aur likha nahi gaya taake comment copy na ho sake
    Comment(const Comment& other);
    Comment& operator=(const Comment& other);
public:
    static const int MAX_TEXT = 200;
    Comment();
    ~Comment() override;
    void setBasics(int newId, int newPostId, int newParentId, int newAuthorId, Time created);
    bool setText(const std::string& newText);
    int getId() const;
    int getPostId() const;
    int getParentId() const;
    int getAuthorId() const;
    const std::string& getText() const;
    Time getCreatedAt() const;
    bool isLikedBy(int userId) const;
    int getLikeCount() const;
    bool toggleLike(int userId);
    bool isCollapsed() const;
    void toggleCollapsed();
    bool addReply(Comment* reply);
    int getReplyCount() const;
    Comment* getReply(int index) const;

    // these three search this comment and everything below it
    Comment* find(int commentId);
    bool removeReply(int commentId);
    int countAll() const;
    int maxId() const;

    // account delete ho to is comment ke neeche us ke likes aur replies hata deta hai
    void purgeUser(int userId);
    void write(std::ostream& out) const override;
    bool read(std::istream& in) override;
};
