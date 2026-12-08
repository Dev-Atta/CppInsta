#pragma once
#include <string>
#include "ui/screens/Screen.h"
#include "ui/screens/PostList.h"

// every visible post that uses one tag
class TagScreen : public Screen {
private:
    std::string tag;
    PostList list;
    void fillList();
public:
    TagScreen(AppContext* context, const std::string& tagText);
    void update() override;
    void draw() const override;
};
