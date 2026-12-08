#pragma once
#include <string>
#include "core/Serializable.h"
#include "core/Time.h"
#include "core/DrawContext.h"
#include "models/Likeable.h"
#include "models/Comment.h"

// abstract hai post header aur footer banata hai aur children beech ka hissa
class Post : public Serializable {
private:
    int id;
    int authorId;
    std::string caption;
    Time createdAt;
    Likeable likes;
    bool hidden;
    int groupId;

    // owns every top level comment in the comments array and deletes them
    Comment** comments;
    int commentCapacity;
    int topCommentCount;
    void growComments();
    float getFooterHeight(float width) const;

    // private aur likha nahi gaya taake post copy na ho
    Post(const Post& other);
    Post& operator=(const Post& other);
public:
    static const int HEADER_HEIGHT = 56;
    static const int MAX_CAPTION = 150;
    Post();
    ~Post() override;
    void setBasics(int newId, int newAuthorId, Time created);
    bool setCaption(const std::string& text);
    int getId() const;
    int getAuthorId() const;
    const std::string& getCaption() const;
    Time getCreatedAt() const;
    int getLikeCount() const;
    bool isLikedBy(int userId) const;

    // returns true when the post is liked after the toggle
    bool toggleLike(int userId);

    // hidden post apne undo time khatam hone ka wait kar rahi hai
    bool isHidden() const;
    void setHidden(bool value);

    bool addComment(Comment* comment);
    bool removeComment(int commentId);
    Comment* findComment(int commentId);
    int getTopCommentCount() const;
    Comment* getTopComment(int index) const;
    int getCommentCount() const;
    int maxCommentId() const;

    virtual int getKindTag() const = 0;
    virtual float getBodyHeight(float width) const = 0;
    virtual void drawBody(const DrawContext& ctx, float y) const = 0;

    // children that react to clicks override this and return true when something changed
    virtual bool onClick(const DrawContext& ctx, float y, Vector2 mouse);
    virtual bool isPinned() const;

    // study group wali post ke paas group id hoti hai aur woh kisi public feed mein nahi dikhti
    int getGroupId() const;
    void setGroupId(int newGroupId);

    // used when an account is deleted to remove its likes and comments and polls also remove votes
    virtual void purgeUser(int userId);

    // caption ya body mein jis tag ya name par tap hua woh deta hai warna khali
    std::string getCaptionWordAt(const DrawContext& ctx, float y, Vector2 mouse) const;
    virtual std::string getBodyWordAt(const DrawContext& ctx, float y, Vector2 mouse) const;

    // the text the owner can change when editing the post
    virtual std::string getEditableText() const;
    virtual bool setEditableText(const std::string& text);

    // post ki pictures taake post ke saath woh bhi delete ho jayen
    virtual int getImageCount() const;
    virtual const std::string& getImageAt(int index) const;

    float getHeight(const DrawContext& ctx) const;
    float draw(const DrawContext& ctx, float y) const;
    bool hitsHeart(const DrawContext& ctx, float y, Vector2 mouse) const;
    bool hitsAuthor(const DrawContext& ctx, float y, Vector2 mouse) const;
    bool hitsComments(const DrawContext& ctx, float y, Vector2 mouse) const;
    bool hitsDelete(const DrawContext& ctx, float y, Vector2 mouse) const;
    bool click(const DrawContext& ctx, float y, Vector2 mouse);
    void write(std::ostream& out) const override;
    bool read(std::istream& in) override;
};
