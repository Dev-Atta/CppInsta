#pragma once
#include "ui/screens/Screen.h"
#include "ui/widgets/Label.h"

// stands in for tabs that are built in a later phase
class PlaceholderScreen : public Screen {
private:
    std::string title;
    Label message;
public:
    PlaceholderScreen(AppContext* context, const std::string& screenTitle, const std::string& text);
    void update() override;
    void draw() const override;
};
