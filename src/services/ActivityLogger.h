#pragma once
#include "core/EventListener.h"

//activity log mein event save hota hai
class ActivityLogger : public EventListener {
public:
    void onEvent(const Event& event) override;
};
