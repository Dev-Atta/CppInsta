#include "ui/screens/ScreenManager.h"
#include "raylib.h"

ScreenManager::ScreenManager() {
    capacity = 8;
    count = 0;
    stack = new Screen*[capacity];
    popRequested = false;
    newRoot = nullptr;
}

ScreenManager::~ScreenManager() {
    clear();
    delete[] stack;
}

// makes a bigger array and copies the pointers over
void ScreenManager::grow() {
    capacity = capacity * 2;
    Screen** bigger = new Screen*[capacity];
    for (int i = 0; i < count; i++) {
        bigger[i] = stack[i];
    }
    delete[] stack;
    stack = bigger;
}

void ScreenManager::push(Screen* screen) {
    if (count == capacity) {
        grow();
    }
    stack[count] = screen;
    count++;
}

// screens only ask to go back because deleting a screen inside its own update would crash
void ScreenManager::requestPop() {
    popRequested = true;
}

// used to move from login to the main window and back
void ScreenManager::replaceAll(Screen* screen) {
    if (newRoot != nullptr) {
        delete newRoot;
    }
    newRoot = screen;
}

void ScreenManager::clear() {
    for (int i = count - 1; i >= 0; i--) {
        delete stack[i];
    }
    count = 0;
    if (newRoot != nullptr) {
        delete newRoot;
        newRoot = nullptr;
    }
}

// runs after the top screen finished its update
void ScreenManager::applyChanges() {
    if (newRoot != nullptr) {
        for (int i = count - 1; i >= 0; i--) {
            delete stack[i];
        }
        count = 0;
        push(newRoot);
        newRoot = nullptr;
        popRequested = false;
        return;
    }
    if (popRequested && count > 1) {
        delete stack[count - 1];
        count--;
    }
    popRequested = false;
}

void ScreenManager::update() {
    if (count == 0) {
        return;
    }
    SetMouseCursor(MOUSE_CURSOR_DEFAULT);
    Screen* top = stack[count - 1];
    top->updateColumn();
    top->handleBack();
    if (IsKeyPressed(KEY_ESCAPE) && count > 1) {
        popRequested = true;
    }
    top->update();
    applyChanges();
}

void ScreenManager::draw() const {
    if (count == 0) {
        return;
    }
    stack[count - 1]->draw();
}
