#pragma once
#include <string>
#include "models/Post.h"
#include "core/EventBus.h"
#include "core/EventListener.h"
#include "services/FeedOrder.h"

class PostManager : public EventListener {
private:
    //OWNS every post in posts[] and deletes them
    Post** posts;
    int count;
    int capacity;
    bool damaged;
    std::string lastError;
    EventBus* bus;
    void grow();
    void publish(int type, int actorId, int ownerId, int targetId) const;
    bool saveComments();
    bool loadComments();
    bool writeCommentTree(std::ostream& out, const Comment& comment) const;

    //private and never written so a manager cannot be copied
    PostManager(const PostManager& other);
    PostManager& operator=(const PostManager& other);
public:
    PostManager();
    ~PostManager() override;
    void setBus(EventBus* newBus);
    int nextId() const;
    int nextCommentId() const;
    void add(Post* post);

    //adds a brand new post, saves it and announces it when it is a notice
    bool publishPost(Post* post);
    int getCount() const;
    Post* getAt(int index) const;
    Post* findById(int id) const;
    void sortPosts(const FeedOrder& order);

    //likes and comments go through here so the right event is published
    bool likePost(int postId, int userId);
    Comment* addComment(int postId, int parentId, int authorId, const std::string& text);
    bool toggleCommentLike(int postId, int commentId, int userId);
    bool deleteComment(int postId, int commentId);

    //deletes the post with its comments and pictures
    bool removePost(int postId);
    int countByAuthor(int authorId) const;
    void removeByAuthor(int authorId);
    void removeByGroup(int groupId);

    //when an account is deleted its posts, likes, comments and votes go away
    void onEvent(const Event& event) override;
    const std::string& getLastError() const;
    bool isDamaged() const;
    bool save();
    bool load();
    void startEmpty();
    void clear();
};
