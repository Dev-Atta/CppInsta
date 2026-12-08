#pragma once
#include "ui/screens/Screen.h"
#include "ui/widgets/Toggle.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/ScrollView.h"

// theme, full screen, accounts, export and delete in one scrolling list
class SettingsScreen : public Screen {
private:
    static const int DELETE_QUESTION = 1;
    ScrollView scroll;
    Toggle themeToggle;
    Toggle fullscreenToggle;
    Button editButton;
    Button addAccountButton;
    Button* switchButtons[3];
    Button exportButton;
    Button aboutButton;
    Button deleteButton;
    Button logoutButton;
    void layout();
    void deleteAccount();
    void leaveToStart();

    // private and never written so a screen cannot be copied
    SettingsScreen(const SettingsScreen& other);
    SettingsScreen& operator=(const SettingsScreen& other);
public:
    SettingsScreen(AppContext* context);
    ~SettingsScreen() override;
    void update() override;
    void draw() const override;
};
