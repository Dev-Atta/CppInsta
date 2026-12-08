#include "ui/screens/WordLinks.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/TagScreen.h"
#include "ui/screens/ProfileScreen.h"
#include "services/UserManager.h"
#include "services/VisibilityRule.h"
#include "core/Session.h"
#include "core/TextParser.h"

bool WordLinks::open(AppContext* ctx, const std::string& word) {
    std::string token = TextParser::cleanToken(word);
    if (token.empty()) {
        return false;
    }
    if (token[0] == '#') {
        ctx->screens->push(new TagScreen(ctx, token));
        return true;
    }
    // a mention opens the profile unless the person is hidden from the viewer
    Account* person = ctx->users->findByUsername(token.substr(1));
    if (person == nullptr || person->getTypeTag() == 5) {
        return false;
    }
    ctx->screens->push(new ProfileScreen(ctx, person, true));
    return true;
}
