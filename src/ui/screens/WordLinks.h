#pragma once
#include <string>
#include "ui/screens/AppContext.h"

// opens the screen behind a tapped #tag or @name
class WordLinks {
public:
    // returns true when the word was a link and a screen was opened
    static bool open(AppContext* ctx, const std::string& word);
};
