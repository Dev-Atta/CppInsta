#pragma once
#include "ui/screens/Screen.h"
#include "ui/screens/PostList.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/Label.h"
#include "services/NewestFirst.h"
#include "services/MostLiked.h"

class HomeScreen : public Screen {
private:
    PostList list;
    Button newestButton;
    Button topButton;
    Label emptyLabel;
    NewestFirst newest;
    MostLiked mostLiked;
    bool byLikes;
    void fillList();
public:
    HomeScreen(AppContext* context);
    void update() override;
    void draw() const override;
};
