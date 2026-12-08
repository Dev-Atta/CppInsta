#include "core/TextParser.h"
#include "core/StringHelper.h"

static bool isWordChar(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_';
}

std::string TextParser::cleanToken(const std::string& word) {
    if (word.size() < 2 || (word[0] != '#' && word[0] != '@')) {
        return "";
    }
    std::string token(1, word[0]);
    for (size_t i = 1; i < word.size(); i++) {
        if (!isWordChar(word[i])) {
            break;
        }
        token += word[i];
    }
    if (token.size() < 2) {
        return "";
    }
    return toLowerText(token);
}

int TextParser::findMarked(const std::string& text, char marker, std::string found[], int maxCount) {
    int count = 0;
    std::string word = "";
    for (size_t i = 0; i <= text.size(); i++) {
        if (i < text.size() && text[i] != ' ' && text[i] != '\n') {
            word += text[i];
            continue;
        }
        if (!word.empty() && word[0] == marker && count < maxCount) {
            std::string token = cleanToken(word);
            bool repeated = false;
            for (int j = 0; j < count; j++) {
                if (found[j] == token) {
                    repeated = true;
                }
            }
            if (!token.empty() && !repeated) {
                found[count] = token;
                count++;
            }
        }
        word = "";
    }
    return count;
}

int TextParser::findTags(const std::string& text, std::string found[], int maxCount) {
    return findMarked(text, '#', found, maxCount);
}

int TextParser::findMentions(const std::string& text, std::string found[], int maxCount) {
    return findMarked(text, '@', found, maxCount);
}
