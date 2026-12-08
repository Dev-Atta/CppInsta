#pragma once
#include "ui/screens/AppContext.h"
#include "ui/widgets/ScrollView.h"
#include "models/Post.h"

// a scrolling column of posts that handles likes, deletes and taps for every screen that lists posts
class PostList {
private:
    AppContext* ctx;

    // the posts are only borrowed from PostManager so this class never deletes them
    Post** items;
    int count;
    int capacity;
    ScrollView scroll;
    float headerHeight;
    float columnX;
    float columnWidth;
    void grow();
    DrawContext makeContext(const Post& post) const;
    void handleClick(Vector2 mouse);

    // private and never written so a list cannot be copied
    PostList(const PostList& other);
    PostList& operator=(const PostList& other);
public:
    PostList(AppContext* context);
    ~PostList();
    void clear();
    void add(Post* post);
    int getCount() const;

    // free room above the first post for a header the screen draws itself
    void setHeaderHeight(float height);
    void layout(float x, float y, float width, float height);
    float getTop() const;
    void beginClip() const;
    void endClip() const;
    void update();
    void draw() const;
};
