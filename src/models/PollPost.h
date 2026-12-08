#pragma once
#include "models/Post.h"
#include "core/IdList.h"

class PollPost : public Post {
private:
    std::string question;
    std::string options[4];
    IdList votes[4];
    int optionCount;
    int getTotalVotes() const;
    int getVoteOf(int userId) const;
public:
    static const int MAX_OPTIONS = 4;
    PollPost();
    bool setQuestion(const std::string& text);
    bool addOption(const std::string& text);
    int getOptionCount() const;
    bool hasVoted(int userId) const;
    bool vote(int userId, int option);
    void purgeUser(int userId) override;
    int getKindTag() const override;
    std::string getEditableText() const override;
    bool setEditableText(const std::string& newText) override;
    float getBodyHeight(float width) const override;
    void drawBody(const DrawContext& ctx, float y) const override;
    bool onClick(const DrawContext& ctx, float y, Vector2 mouse) override;
    void write(std::ostream& out) const override;
    bool read(std::istream& in) override;
};
