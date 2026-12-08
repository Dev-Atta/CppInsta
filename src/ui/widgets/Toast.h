#pragma once
#include <string>

//a short message at the bottom of the window that fades after two seconds
class Toast {
private:
    std::string text;
    double shownAt;
    bool visible;
public:
    static const double SHOW_SECONDS;
    Toast();
    void show(const std::string& message);
    void draw() const;
};
