#include "core/Theme.h"

// creates the one shared theme
Theme Theme::instance;

// private so no second theme can be made
Theme::Theme() {
    dark = false;
}

// every screen gets the same theme
Theme& Theme::get() {
    return instance;
}

void Theme::setDark(bool value) {
    dark = value;
}

bool Theme::isDark() const {
    return dark;
}

Color Theme::background() const {
    if (dark) {
        return GetColor(0x13111CFF);
    }
    return GetColor(0xFAF7F5FF);
}

Color Theme::card() const {
    if (dark) {
        return GetColor(0x1D192BFF);
    }
    return GetColor(0xFFFFFFFF);
}

Color Theme::subtleBackground() const {
    if (dark) {
        return GetColor(0x252036FF);
    }
    return GetColor(0xF4EFF6FF);
}

Color Theme::border() const {
    if (dark) {
        return GetColor(0x322B47FF);
    }
    return GetColor(0xDEC0F1FF);
}

Color Theme::text() const {
    if (dark) {
        return GetColor(0xF4F1F8FF);
    }
    return GetColor(0x1E1B2EFF);
}

Color Theme::secondaryText() const {
    if (dark) {
        return GetColor(0xA59EB8FF);
    }
    return GetColor(0x5C5673FF);
}

Color Theme::accent() const {
    return GetColor(0xCA99D0FF);
}

Color Theme::accentHover() const {
    if (dark) {
        return GetColor(0xD8B2DDFF);
    }
    return GetColor(0xB57EBCFF);
}

// dark text that stays readable on the soft purple accent
Color Theme::onAccent() const {
    return GetColor(0x1E1B2EFF);
}

Color Theme::link() const {
    if (dark) {
        return GetColor(0xCA99D0FF);
    }
    return GetColor(0x885290FF);
}

Color Theme::secondaryAccent() const {
    if (dark) {
        return GetColor(0xA794F5FF);
    }
    return GetColor(0x957FEFFF);
}

Color Theme::success() const {
    if (dark) {
        return GetColor(0x38B2A3FF);
    }
    return GetColor(0x2A9D8FFF);
}

Color Theme::warning() const {
    if (dark) {
        return GetColor(0xF0B454FF);
    }
    return GetColor(0xE09F3EFF);
}

Color Theme::error() const {
    if (dark) {
        return GetColor(0xF06A82FF);
    }
    return GetColor(0xD94E67FF);
}
