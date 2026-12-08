#pragma once
#include "ui/screens/Screen.h"

class ScreenManager {
private:
    // OWNS every screen in stack[] and deletes them
    Screen** stack;
    int count;
    int capacity;
    bool popRequested;
    Screen* newRoot;
    void grow();
    void applyChanges();

    // private and never written so a manager cannot be copied
    ScreenManager(const ScreenManager& other);
    ScreenManager& operator=(const ScreenManager& other);
public:
    ScreenManager();
    ~ScreenManager();
    void push(Screen* screen);
    void requestPop();
    void replaceAll(Screen* screen);
    void clear();
    void update();
    void draw() const;
};
