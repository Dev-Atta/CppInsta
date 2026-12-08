#include "ui/screens/TagScreen.h"
#include "services/SearchEngine.h"
#include "core/Session.h"
#include "core/DrawHelper.h"
#include "core/Theme.h"

TagScreen::TagScreen(AppContext* context, const std::string& tagText) : Screen(context, true), tag(tagText), list(context) {
}

void TagScreen::fillList() {
    const int MAX_RESULTS = 200;
    Post* found[MAX_RESULTS];
    int total = ctx->search->findTag(tag, ctx->session->getCurrent()->getId(), found, MAX_RESULTS);
    list.clear();
    for (int i = 0; i < total; i++) {
        list.add(found[i]);
    }
}

void TagScreen::update() {
    float viewTop = Screen::TOP_BAR_HEIGHT;
    list.layout(colX, viewTop, colWidth, colHeight - viewTop - bottomInset);
    fillList();
    list.update();
}

void TagScreen::draw() const {
    drawBackground();
    if (list.getCount() == 0) {
        drawLabel("No posts use " + tag + " yet", colX + 16, Screen::TOP_BAR_HEIGHT + 30, 16, Theme::get().secondaryText());
    }
    list.draw();
    drawTopBar(tag);
}
