#pragma once

// an action the user can undo: run it now, 
// then make it permanent after the undo time ends

class Action {
public:
    virtual ~Action();
    virtual void execute() = 0;
    virtual void undo() = 0;
    virtual void commit() = 0;
};
