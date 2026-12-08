#pragma once
#include <string>

// finds #tags and @mentions inside captions and text posts
class TextParser {
public:
    static const int MAX_FOUND = 10;

    // turns a tapped word like "#Fast," into "#fast" or returns "" when it is not a tag or mention
    static std::string cleanToken(const std::string& word);

    // fills found[] with the clean tags or mentions in the text and returns how many were found
    static int findTags(const std::string& text, std::string found[], int maxCount);
    static int findMentions(const std::string& text, std::string found[], int maxCount);
private:
    static int findMarked(const std::string& text, char marker, std::string found[], int maxCount);
};
