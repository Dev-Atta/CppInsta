#pragma once
#include "core/Action.h"

//keeps one action waiting for its 5 second undo time
class ActionManager {
private:
    Action* pending;
    double startedAt;

    //private and never written so a manager cannot be copied
    ActionManager(const ActionManager& other);
    ActionManager& operator=(const ActionManager& other);
public:
    static const int UNDO_SECONDS = 5;
    ActionManager();
    ~ActionManager();

    //action apne paas le kar run karo
    void start(Action* action);
    bool isPending() const;
    double secondsLeft() const;
    void undo();
    void update();

    //finishes the waiting action at once, used when the program closes
    void commitNow();
};
