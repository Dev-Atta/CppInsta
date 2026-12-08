#include "core/EventBus.h"

EventBus::EventBus() {
    count = 0;
}

bool EventBus::addListener(EventListener* listener) {
    if (count == MAX_LISTENERS) {
        return false;
    }
    listeners[count] = listener;
    count++;
    return true;
}

void EventBus::publish(const Event& event) const {
    for (int i = 0; i < count; i++) {
        listeners[i]->onEvent(event);
    }
}
