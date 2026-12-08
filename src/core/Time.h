#pragma once
#include <string>

// a moment in time stored as seconds since 1970
class Time {
private:
    long seconds;
public:
    Time();
    Time(long s);
    static Time now();
    long getSeconds() const;

    bool operator<(const Time& other) const;

    long operator-(const Time& other) const;

    // just now, 5 min ago, 3 h ago, Yesterday, 4 days ago or 12 Mar
    std::string toLabel() const;
};
