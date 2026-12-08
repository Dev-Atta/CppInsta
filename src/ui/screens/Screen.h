#pragma once
#include <string>
#include "ui/screens/AppContext.h"

class Screen {
protected:
    AppContext* ctx;
    float colX;
    float colWidth;
    float colHeight;
    float bottomInset;
    bool hasBack;
    void drawBackground() const;
    void drawTopBar(const std::string& title) const;
public:
    static const int TOP_BAR_HEIGHT = 50;
    Screen(AppContext* context, bool showBack);

    // virtual so every screen is deleted correctly
    virtual ~Screen();

    void setBottomInset(float inset);
    void updateColumn();
    void handleBack();
    virtual void update() = 0;
    virtual void draw() const = 0;
};
