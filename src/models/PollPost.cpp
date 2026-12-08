#include "models/PollPost.h"
#include "core/BinaryIO.h"
#include "core/DrawHelper.h"
#include "core/Theme.h"

PollPost::PollPost() {
    optionCount = 0;
}

bool PollPost::setQuestion(const std::string& text) {
    if (text.empty() || text.size() > 100) {
        return false;
    }
    question = text;
    return true;
}

bool PollPost::addOption(const std::string& text) {
    if (optionCount == MAX_OPTIONS || text.empty() || text.size() > 40) {
        return false;
    }
    options[optionCount] = text;
    optionCount++;
    return true;
}

int PollPost::getOptionCount() const {
    return optionCount;
}

int PollPost::getTotalVotes() const {
    int total = 0;
    for (int i = 0; i < optionCount; i++) {
        total += votes[i].getCount();
    }
    return total;
}

// user ne jo option chuna woh deta hai warna minus one
int PollPost::getVoteOf(int userId) const {
    for (int i = 0; i < optionCount; i++) {
        if (votes[i].contains(userId)) {
            return i;
        }
    }
    return -1;
}

bool PollPost::hasVoted(int userId) const {
    return getVoteOf(userId) != -1;
}

bool PollPost::vote(int userId, int option) {
    if (option < 0 || option >= optionCount || hasVoted(userId)) {
        return false;
    }
    return votes[option].add(userId);
}

void PollPost::purgeUser(int userId) {
    Post::purgeUser(userId);
    for (int i = 0; i < optionCount; i++) {
        votes[i].remove(userId);
    }
}

int PollPost::getKindTag() const {
    return 4;
}

float PollPost::getBodyHeight(float width) const {
    return 24 + measureWrapped(question, width - 24, 19) + optionCount * 48;
}

void PollPost::drawBody(const DrawContext& ctx, float y) const {
    float questionHeight = drawWrapped(question, ctx.x + 12, y + 12, ctx.width - 24, 19, Theme::get().text());
    float rowY = y + 24 + questionHeight;
    bool voted = hasVoted(ctx.viewerId);
    int total = getTotalVotes();
    int mine = getVoteOf(ctx.viewerId);
    for (int i = 0; i < optionCount; i++) {
        Rectangle row = {ctx.x + 12, rowY + i * 48, ctx.width - 24, 40};
        DrawRectangleRounded(row, 0.3f, 8, Theme::get().subtleBackground());
        if (voted) {
            // the filled part shows the share of votes
            float share = 0;
            if (total > 0) {
                share = (float)votes[i].getCount() / total;
            }
            DrawRectangleRounded(Rectangle{row.x, row.y, row.width * share, row.height}, 0.3f, 8, Theme::get().secondaryAccent());
            std::string percent = std::to_string((int)(share * 100)) + "%";
            drawLabel(percent, row.x + row.width - 50, row.y + 11, 17, Theme::get().text());
        }
        if (i == mine) {
            DrawRectangleRoundedLinesEx(row, 0.3f, 8, 2, Theme::get().accent());
        }
        drawLabel(options[i], row.x + 12, row.y + 11, 17, Theme::get().text());
    }
}

bool PollPost::onClick(const DrawContext& ctx, float y, Vector2 mouse) {
    float rowStart = y + 24 + measureWrapped(question, ctx.width - 24, 19);
    float offset = mouse.y - rowStart;
    if (offset < 0) {
        return false;
    }
    int option = (int)(offset / 48);
    return vote(ctx.viewerId, option);
}

void PollPost::write(std::ostream& out) const {
    Post::write(out);
    writeString(out, question);
    writeInt(out, optionCount);
    for (int i = 0; i < optionCount; i++) {
        writeString(out, options[i]);
        votes[i].write(out);
    }
}

bool PollPost::read(std::istream& in) {
    if (!Post::read(in) || !readString(in, question) || !readInt(in, optionCount)) {
        return false;
    }
    if (optionCount < 0 || optionCount > MAX_OPTIONS) {
        return false;
    }
    for (int i = 0; i < optionCount; i++) {
        if (!readString(in, options[i]) || !votes[i].read(in)) {
            return false;
        }
    }
    return true;
}

std::string PollPost::getEditableText() const {
    return question;
}

bool PollPost::setEditableText(const std::string& newText) {
    return setQuestion(newText);
}
