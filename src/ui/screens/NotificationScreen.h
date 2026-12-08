#pragma once
#include "ui/screens/Screen.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/ScrollView.h"

// follow requests first then the notifications, newest on top
class NotificationScreen : public Screen {
private:
    Button markAllButton;
    Button clearButton;
    ScrollView scroll;

    // ids of the people who asked to follow the current user
    int* requestIds;
    int requestCount;
    int capacity;
    void openTarget(int row);

    // private and never written so a screen cannot be copied
    NotificationScreen(const NotificationScreen& other);
    NotificationScreen& operator=(const NotificationScreen& other);
public:
    NotificationScreen(AppContext* context);
    ~NotificationScreen() override;
    void update() override;
    void draw() const override;
};
