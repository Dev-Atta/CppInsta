#include "ui/screens/ExploreScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/PostDetailScreen.h"
#include "ui/screens/ProfileScreen.h"
#include "ui/screens/CampusScreen.h"
#include "services/PostManager.h"
#include "services/UserManager.h"
#include "services/ImageStore.h"
#include "services/VisibilityRule.h"
#include "services/SearchEngine.h"
#include "core/Session.h"
#include "core/Theme.h"
#include "core/DrawHelper.h"

const float TILE_GAP = 4;
const float RESULT_ROW = 56;
const float SECTION_HEIGHT = 30;

ExploreScreen::ExploreScreen(AppContext* context) : Screen(context, false),
    searchBox("Search people, posts or #tags", 40, false),
    campusButton("Campus", false) {
    capacity = 16;
    tileCount = 0;
    tiles = new Post*[capacity];
    peopleCount = 0;
    postCount = 0;
}

ExploreScreen::~ExploreScreen() {
    delete[] tiles;
}

bool ExploreScreen::searching() const {
    return !searchBox.getText().empty();
}

float ExploreScreen::getGridTop() const {
    return Screen::TOP_BAR_HEIGHT + 56;
}

void ExploreScreen::fillTiles() {
    int myId = ctx->session->getCurrent()->getId();
    ctx->posts->sortPosts(mostLiked);
    tileCount = 0;
    for (int i = 0; i < ctx->posts->getCount(); i++) {
        Post* post = ctx->posts->getAt(i);
        if (post->isHidden() || !ctx->visibility->canSeePost(*post, myId)) {
            continue;
        }
        if (tileCount == capacity) {
            capacity = capacity * 2;
            Post** bigger = new Post*[capacity];
            for (int j = 0; j < tileCount; j++) {
                bigger[j] = tiles[j];
            }
            delete[] tiles;
            tiles = bigger;
        }
        tiles[tileCount] = post;
        tileCount++;
    }
}

// runs on every frame so the results follow every key that is typed
void ExploreScreen::fillResults() {
    int myId = ctx->session->getCurrent()->getId();
    const std::string& query = searchBox.getText();
    peopleCount = 0;
    if (query[0] == '#') {
        postCount = ctx->search->findTag(query, myId, postResults, MAX_POSTS);
        return;
    }
    peopleCount = ctx->search->findPeople(query, myId, peopleIds, MAX_PEOPLE);
    postCount = ctx->search->findPosts(query, myId, postResults, MAX_POSTS);
}

float ExploreScreen::getTileSize() const {
    return (colWidth - 4 * TILE_GAP) / 3;
}

// the same post draw is used here with a small width and compact set to true
DrawContext ExploreScreen::makeContext(float size) const {
    DrawContext drawContext;
    drawContext.x = 0;
    drawContext.y = 0;
    drawContext.width = size;
    drawContext.viewerId = ctx->session->getCurrent()->getId();
    drawContext.textures = ctx->images;
    drawContext.canDelete = false;
    drawContext.compact = true;
    return drawContext;
}

void ExploreScreen::updateGrid() {
    float viewTop = getGridTop();
    scroll.setBounds(colX, viewTop, colWidth, colHeight - viewTop - bottomInset);
    fillTiles();
    float size = getTileSize();
    int rows = (tileCount + 2) / 3;
    scroll.setContentHeight(rows * (size + TILE_GAP) + TILE_GAP);
    scroll.update();
    if (!scroll.isHovered()) {
        return;
    }
    Vector2 mouse = GetMousePosition();
    float localX = mouse.x - colX - TILE_GAP;
    float localY = mouse.y - viewTop + scroll.getOffset() - TILE_GAP;
    int column = (int)(localX / (size + TILE_GAP));
    int row = (int)(localY / (size + TILE_GAP));
    int index = row * 3 + column;
    bool insideTile = localX >= 0 && localY >= 0 && column < 3 && index < tileCount;
    if (insideTile) {
        SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            ctx->screens->push(new PostDetailScreen(ctx, tiles[index]->getId()));
        }
    }
}

// people rows come first and post rows after them, each part with a small heading
void ExploreScreen::updateResults() {
    float viewTop = getGridTop();
    scroll.setBounds(colX, viewTop, colWidth, colHeight - viewTop - bottomInset);
    fillResults();
    float total = 0;
    if (peopleCount > 0) {
        total += SECTION_HEIGHT + peopleCount * RESULT_ROW;
    }
    if (postCount > 0) {
        total += SECTION_HEIGHT + postCount * RESULT_ROW;
    }
    scroll.setContentHeight(total);
    scroll.update();
    if (!scroll.isHovered()) {
        return;
    }
    float localY = GetMousePosition().y - viewTop + scroll.getOffset();
    if (peopleCount > 0) {
        float start = SECTION_HEIGHT;
        int row = (int)((localY - start) / RESULT_ROW);
        if (localY >= start && row < peopleCount) {
            SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                Account* person = ctx->users->findById(peopleIds[row]);
                if (person != nullptr) {
                    ctx->screens->push(new ProfileScreen(ctx, person, true));
                }
            }
            return;
        }
        localY -= SECTION_HEIGHT + peopleCount * RESULT_ROW;
    }
    if (postCount > 0) {
        int row = (int)((localY - SECTION_HEIGHT) / RESULT_ROW);
        if (localY >= SECTION_HEIGHT && row < postCount) {
            SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                ctx->screens->push(new PostDetailScreen(ctx, postResults[row]->getId()));
            }
        }
    }
}

void ExploreScreen::update() {
    searchBox.setBounds(colX + 16, Screen::TOP_BAR_HEIGHT + 8, colWidth - 32, 40);
    campusButton.setBounds(colX + colWidth - 100, 9, 88, 32);
    searchBox.update();
    campusButton.update();
    if (campusButton.wasClicked()) {
        ctx->screens->push(new CampusScreen(ctx));
        return;
    }
    if (searching()) {
        updateResults();
    } else {
        updateGrid();
    }
}

void ExploreScreen::drawGrid() const {
    float viewTop = getGridTop();
    float size = getTileSize();
    BeginScissorMode((int)colX, (int)viewTop, (int)colWidth, (int)(colHeight - viewTop - bottomInset));
    for (int i = 0; i < tileCount; i++) {
        float x = colX + TILE_GAP + (i % 3) * (size + TILE_GAP);
        float y = viewTop + TILE_GAP + (i / 3) * (size + TILE_GAP) - scroll.getOffset();
        if (y + size < viewTop || y > colHeight) {
            continue;
        }
        DrawContext drawContext = makeContext(size);
        drawContext.x = x;

        // each tile is cut to a square so tall posts do not spill over
        BeginScissorMode((int)x, (int)y, (int)size, (int)size);
        DrawRectangleRec(Rectangle{x, y, size, size}, Theme::get().subtleBackground());
        tiles[i]->draw(drawContext, y);
        EndScissorMode();
        BeginScissorMode((int)colX, (int)viewTop, (int)colWidth, (int)(colHeight - viewTop - bottomInset));
    }
    EndScissorMode();
    if (tileCount == 0) {
        drawLabel("Nothing to explore yet", colX + 16, viewTop + 40, 16, Theme::get().secondaryText());
    }
}

void ExploreScreen::drawResults() const {
    float viewTop = getGridTop();
    scroll.begin();
    float y = viewTop - scroll.getOffset();
    if (peopleCount > 0) {
        drawLabel("People", colX + 16, y + 6, 16, Theme::get().secondaryText());
        y += SECTION_HEIGHT;
        for (int i = 0; i < peopleCount; i++) {
            Account* person = ctx->users->findById(peopleIds[i]);
            if (person != nullptr) {
                drawAvatar(colX + 40, y + 28, 20, person->getDisplayName(), person->getId());
                drawLabel(person->getDisplayName(), colX + 72, y + 8, 17, Theme::get().text());
                drawLabel("@" + person->getUsername() + "  -  " + person->getTypeName(), colX + 72, y + 32, 13, Theme::get().secondaryText());
            }
            y += RESULT_ROW;
        }
    }
    if (postCount > 0) {
        drawLabel("Posts", colX + 16, y + 6, 16, Theme::get().secondaryText());
        y += SECTION_HEIGHT;
        for (int i = 0; i < postCount; i++) {
            Account* author = ctx->users->findById(postResults[i]->getAuthorId());
            std::string name = "Unknown";
            if (author != nullptr) {
                name = author->getDisplayName();
            }
            std::string preview = postResults[i]->getCaption();
            if (preview.empty()) {
                preview = postResults[i]->getEditableText();
            }
            if (preview.size() > 38) {
                preview = preview.substr(0, 38) + "...";
            }
            drawLabel(name, colX + 16, y + 8, 17, Theme::get().text());
            drawLabel(preview, colX + 16, y + 32, 14, Theme::get().secondaryText());
            y += RESULT_ROW;
        }
    }
    if (peopleCount == 0 && postCount == 0) {
        drawLabel("No results", colX + 16, viewTop + 20, 16, Theme::get().secondaryText());
    }
    scroll.end();
}

void ExploreScreen::draw() const {
    drawBackground();
    if (searching()) {
        drawResults();
    } else {
        drawGrid();
    }
    scroll.draw();
    drawTopBar("Explore");
    campusButton.draw();
    DrawRectangleRec(Rectangle{colX, (float)Screen::TOP_BAR_HEIGHT, colWidth, 56}, Theme::get().background());
    searchBox.draw();
}
