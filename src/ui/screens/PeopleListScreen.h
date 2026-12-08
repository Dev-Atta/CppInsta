#pragma once
#include "ui/screens/Screen.h"
#include "ui/widgets/TextBox.h"
#include "ui/widgets/ScrollView.h"
#include "models/Account.h"

enum PeopleMode {
    PEOPLE_FOLLOWERS = 1,
    PEOPLE_FOLLOWING = 2
};

// one class for both lists, the mode says which one to show
class PeopleListScreen : public Screen {
private:
    Account* owner;
    int mode;
    TextBox search;
    ScrollView scroll;

    // ids found in the graph and the ones left after the search filter
    int* found;
    Account** shown;
    int shownCount;
    int capacity;
    void fillList();

    // private and never written so a screen cannot be copied
    PeopleListScreen(const PeopleListScreen& other);
    PeopleListScreen& operator=(const PeopleListScreen& other);
public:
    PeopleListScreen(AppContext* context, Account* account, int listMode);
    ~PeopleListScreen() override;
    void update() override;
    void draw() const override;
};
