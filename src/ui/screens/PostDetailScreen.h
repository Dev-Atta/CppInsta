#pragma once
#include <string>
#include "ui/screens/Screen.h"
#include "ui/widgets/TextBox.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/ScrollView.h"
#include "models/Post.h"
#include "models/Comment.h"

// one post with its comments, replies and the box to write a new comment
class PostDetailScreen : public Screen {
private:
    static const int MAX_DEPTH = 2;
    int postId;
    int replyTo;
    std::string replyName;
    bool editing;
    std::string message;
    ScrollView scroll;
    TextBox replyBox;
    TextBox editBox;
    Button sendButton;
    Button cancelReplyButton;
    Button editButton;
    Button saveButton;
    Button cancelEditButton;
    float baseY;
    float editRowY;
    float commentsY;

    Post* getPost() const;
    DrawContext makeContext(const Post& post) const;
    bool isMyPost(const Post& post) const;
    void layout(const Post& post);
    bool commentVisible(const Comment& comment, const Post& post) const;
    float commentTextHeight(const Comment& comment, int depth) const;
    float commentHeight(const Comment& comment, const Post& post, int depth) const;
    float drawComment(const Comment& comment, const Post& post, int depth, float y) const;
    bool clickComment(Comment& comment, const Post& post, int depth, float& y, Vector2 mouse);
    void clickPost(Post& post, Vector2 mouse);
    void sendComment();
public:
    PostDetailScreen(AppContext* context, int id);
    void update() override;
    void draw() const override;
};
