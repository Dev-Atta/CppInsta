#include "core/Time.h"
#include <ctime>

Time::Time() {
    seconds = 0;
}

Time::Time(long s) {
    seconds = s;
}

Time Time::now() {
    return Time(time(nullptr));
}

long Time::getSeconds() const {
    return seconds;
}

bool Time::operator<(const Time& other) const {
    return seconds < other.seconds;
}

long Time::operator-(const Time& other) const {
    return seconds - other.seconds;
}

// recent times count back from now and anything older than a week shows its date like 12 Mar
std::string Time::toLabel() const {
    long diff = Time::now() - *this;
    if (diff < 60) {
        return "just now";
    }
    if (diff < 3600) {
        return std::to_string(diff / 60) + " min ago";
    }
    if (diff < 86400) {
        return std::to_string(diff / 3600) + " h ago";
    }
    if (diff < 172800) {
        return "Yesterday";
    }
    if (diff < 604800) {
        return std::to_string(diff / 86400) + " days ago";
    }
    time_t raw = seconds;
    char text[16];
    strftime(text, 16, "%d %b", localtime(&raw));

    // strftime writes 05 Mar so the leading zero is skipped
    if (text[0] == '0') {
        return std::string(text + 1);
    }
    return std::string(text);
}
