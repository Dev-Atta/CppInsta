#pragma once
#include "raylib.h"
#include "ui/screens/Screen.h"

// holds the six tabs and the bar at the bottom
class MainScreen : public Screen {
private:
    static const int TAB_COUNT = 6;
    static const int BAR_HEIGHT = 56;
    Screen* tabs[6];
    int current;
    Rectangle getUndoArea() const;
public:
    MainScreen(AppContext* context);
    ~MainScreen() override;
    void update() override;
    void draw() const override;
};
