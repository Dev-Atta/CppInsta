#pragma once
#include <string>

class RollNumber {
private:
    std::string value;
    static bool isValid(const std::string& s);
public:
    bool set(const std::string& s);
    const std::string& get() const;
};