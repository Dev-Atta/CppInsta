#pragma once
#include "core/EventListener.h"

// the bell on the door: managers publish events and listeners react
class EventBus {
private:
    static const int MAX_LISTENERS = 8;

    // the listeners are only borrowed so the bus never deletes them
    EventListener* listeners[8];
    int count;
public:
    EventBus();
    bool addListener(EventListener* listener);
    void publish(const Event& event) const;
};
