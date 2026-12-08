#include "ui/screens/PeopleListScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/ProfileScreen.h"
#include "services/UserManager.h"
#include "services/SocialGraph.h"
#include "core/Session.h"
#include "core/StringHelper.h"
#include "core/DrawHelper.h"
#include "core/Theme.h"

const float ROW_HEIGHT = 64;

PeopleListScreen::PeopleListScreen(AppContext* context, Account* account, int listMode) : Screen(context, true),
    owner(account),
    mode(listMode),
    search("Search", 30, false) {
    capacity = ctx->users->getCount() + 1;
    found = new int[capacity];
    shown = new Account*[capacity];
    shownCount = 0;
}

PeopleListScreen::~PeopleListScreen() {
    delete[] found;
    delete[] shown;
}

void PeopleListScreen::fillList() {
    int total = 0;
    if (mode == PEOPLE_FOLLOWERS) {
        total = ctx->graph->getFollowers(owner->getId(), found, capacity);
    } else {
        total = ctx->graph->getFollowing(owner->getId(), found, capacity);
    }
    int myId = ctx->session->getCurrent()->getId();
    shownCount = 0;
    for (int i = 0; i < total; i++) {
        Account* person = ctx->users->findById(found[i]);
        if (person == nullptr || ctx->graph->isBlocked(myId, person->getId())) {
            continue;
        }
        bool matches = search.getText().empty() || containsText(person->getDisplayName(), search.getText()) || containsText(person->getUsername(), search.getText());
        if (matches) {
            shown[shownCount] = person;
            shownCount++;
        }
    }
}

void PeopleListScreen::update() {
    search.setBounds(colX + 16, Screen::TOP_BAR_HEIGHT + 10, colWidth - 32, 44);
    float listTop = Screen::TOP_BAR_HEIGHT + 64;
    scroll.setBounds(colX, listTop, colWidth, colHeight - listTop);
    search.update();
    fillList();
    scroll.setContentHeight(shownCount * ROW_HEIGHT);
    scroll.update();
    if (scroll.isHovered() && shownCount > 0) {
        SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
    }
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && scroll.isHovered()) {
        int row = (int)((GetMousePosition().y - listTop + scroll.getOffset()) / ROW_HEIGHT);
        if (row >= 0 && row < shownCount) {
            ctx->screens->push(new ProfileScreen(ctx, shown[row], true));
        }
    }
}

void PeopleListScreen::draw() const {
    drawBackground();
    float listTop = Screen::TOP_BAR_HEIGHT + 64;
    scroll.begin();
    for (int i = 0; i < shownCount; i++) {
        float y = listTop + i * ROW_HEIGHT - scroll.getOffset();
        drawAvatar(colX + 40, y + 32, 22, shown[i]->getDisplayName(), shown[i]->getId());
        drawLabel(shown[i]->getDisplayName(), colX + 76, y + 12, 17, Theme::get().text());
        drawLabel("@" + shown[i]->getUsername() + "  -  " + shown[i]->getTypeName(), colX + 76, y + 36, 14, Theme::get().secondaryText());
    }
    if (shownCount == 0) {
        drawLabel("Nobody here yet", colX + 16, listTop + 20, 16, Theme::get().secondaryText());
    }
    scroll.end();
    scroll.draw();
    std::string title = "Followers";
    if (mode == PEOPLE_FOLLOWING) {
        title = "Following";
    }
    drawTopBar(title);
    search.draw();
}
