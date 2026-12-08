#pragma once
#include "core/Event.h"

// anything that wants to hear about events extends this
class EventListener {
public:
    virtual ~EventListener();
    virtual void onEvent(const Event& event) = 0;
};
