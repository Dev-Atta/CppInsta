#pragma once
#include "raylib.h"

class Theme {
private:
    static Theme instance;
    bool dark;
    Theme();
public:
    static Theme& get();
    void setDark(bool value);
    bool isDark() const;

    Color background() const;
    Color card() const;
    Color subtleBackground() const;
    Color border() const;
    Color text() const;
    Color secondaryText() const;
    Color accent() const;
    Color accentHover() const;
    Color onAccent() const;
    Color link() const;
    Color secondaryAccent() const;
    Color success() const;
    Color warning() const;
    Color error() const;
};
