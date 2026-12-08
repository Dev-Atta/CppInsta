#include "core/StringHelper.h"

std::string toLowerText(const std::string& text) {
    std::string result = text;
    for (size_t i = 0; i < result.size(); i++) {
        if (result[i] >= 'A' && result[i] <= 'Z') {
            result[i] = result[i] + 32;
        }
    }
    return result;
}

// find returns npos when the part is not inside the text
bool containsText(const std::string& text, const std::string& part) {
    return toLowerText(text).find(toLowerText(part)) != std::string::npos;
}
