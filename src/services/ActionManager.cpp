#include "services/ActionManager.h"
#include "raylib.h"

ActionManager::ActionManager() {
    pending = nullptr;
    startedAt = 0;
}

ActionManager::~ActionManager() {commitNow();}

void ActionManager::start(Action* action) {
    commitNow();
    pending = action;
    pending->execute();
    startedAt = GetTime();
}

bool ActionManager::isPending() const {return pending != nullptr;}

double ActionManager::secondsLeft() const {
    if (pending == nullptr) {
        return 0;
    }
    return UNDO_SECONDS - (GetTime() - startedAt);
}

void ActionManager::undo() {
    if (pending == nullptr) {
        return;
    }
    pending->undo();
    delete pending;
    pending = nullptr;
}

void ActionManager::update() {
    if (pending != nullptr && GetTime() - startedAt >= UNDO_SECONDS) {commitNow();}
}

void ActionManager::commitNow() {
    if (pending == nullptr) {
        return;
    }
    pending->commit();
    delete pending;
    pending = nullptr;
}
