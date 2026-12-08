#pragma once
#include <string>

// the one place that lower-cases text so searches ignore case everywhere
std::string toLowerText(const std::string& text);
bool containsText(const std::string& text, const std::string& part);
