#pragma once
#include "ui/screens/Screen.h"
#include "ui/widgets/Label.h"
#include "ui/widgets/Button.h"

// shown at startup when a data file cannot be read
class ErrorScreen : public Screen {
private:
    Label heading;
    Label line1;
    Label line2;
    Button freshButton;
    Button quitButton;
public:
    ErrorScreen(AppContext* context);
    void update() override;
    void draw() const override;
};
