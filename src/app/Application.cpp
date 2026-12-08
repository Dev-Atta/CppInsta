#include "app/Application.h"
#include "ui/screens/LoginScreen.h"
#include "ui/screens/ErrorScreen.h"
#include "services/TextFiles.h"
#include "ui/widgets/Toast.h"
#include "core/DrawHelper.h"
#include "core/Theme.h"
#include "raylib.h"
#include "resource_dir.h"

Application::Application() : visibility(users, graph), search(users, posts, graph, visibility) {
    context.users = &users;
    context.posts = &posts;
    context.images = &images;
    context.session = &session;
    context.screens = &screens;
    context.graph = &graph;
    context.notifications = &notifications;
    context.actions = &actions;
    context.visibility = &visibility;
    context.chats = &chats;
    context.groups = &groups;
    context.search = &search;
    context.badges = &badges;
    context.toast = &toast;
    context.modal = &modal;
    showLayout = false;
    context.requestedTab = -1;
    context.quitRequested = false;

    //the managers publish to the bus and the notification manager and logger listen
    posts.setBus(&bus);
    graph.setBus(&bus);
    users.setBus(&bus);
    chats.setBus(&bus);
    chats.setUsers(&users);
    groups.setPosts(&posts);
    notifications.setSources(&users, &graph);
    bus.addListener(&notifications);
    bus.addListener(&logger);
    //these four clean up after a deleted account
    bus.addListener(&posts);
    bus.addListener(&graph);
    bus.addListener(&chats);
    bus.addListener(&groups);
}

void Application::run() {
    InitWindow(480, 820, "FASTgram");
    SetWindowState(FLAG_WINDOW_RESIZABLE);
    SetWindowMinSize(360, 640);
    SetTargetFPS(60);

    //Esc is used to go back so it must not close the window
    SetExitKey(KEY_NULL);

    //after this the program runs inside the resources folder
    SearchAndSetResourceDir("resources");
    MakeDirectory("../data");

    Theme::get().setDark(loadTheme());
    users.load();
    posts.load();
    graph.load();
    notifications.load();
    chats.load();
    groups.load();

    bool damaged = users.isDamaged() || posts.isDamaged() || graph.isDamaged() || notifications.isDamaged() || chats.isDamaged() || groups.isDamaged();
    if (damaged) {
        screens.push(new ErrorScreen(&context));
    } else {
        users.ensureAdmin();
        users.ensureBot();
        users.save();
        writeTagsIndex(posts);
        screens.push(new LoginScreen(&context));
    }

    while (true) {
        if (WindowShouldClose() || context.quitRequested) {break;}
        actions.update();
        chats.update();
        if (IsKeyPressed(KEY_F11)) {ToggleFullscreen();}
        if (IsKeyPressed(KEY_F1)) {showLayout = !showLayout;}
        //while a question is open only the question reacts
        bool modalWasOpen = modal.isOpen();
        modal.update();
        if (!modalWasOpen) {
            screens.update();
        }
        BeginDrawing();
        ClearBackground(Theme::get().subtleBackground());
        screens.draw();
        toast.draw();
        drawOverlay();
        modal.draw();
        EndDrawing();
    }

    //finish a waiting delete, save everything then free the screens before the window closes
    actions.commitNow();
    users.save();
    posts.save();
    graph.save();
    notifications.save();
    chats.save();
    groups.save();
    saveTheme(Theme::get().isDark());
    screens.clear();
    images.clear();
    CloseWindow();
}

//F1 shows the column the app lives in and the keyboard shortcuts
void Application::drawOverlay() const {
    if (!showLayout) {
        return;
    }
    float width = 480;
    if (GetScreenWidth() < width) {width = (float)GetScreenWidth();}
    float x = (GetScreenWidth() - width) / 2;
    DrawRectangleLinesEx(Rectangle{x, 0, width, (float)GetScreenHeight()}, 2, RED);
    DrawRectangle((int)x + 10, 60, (int)width - 20, 120, Fade(BLACK, 0.75f));
    drawLabel("Layout overlay (F1)", x + 20, 70, 16, WHITE);
    drawLabel("Esc: back    Ctrl+N: new post", x + 20, 100, 15, WHITE);
    drawLabel("F11: full screen    F1: this overlay", x + 20, 126, 15, WHITE);
    drawLabel("Window: " + std::to_string(GetScreenWidth()) + " x " + std::to_string(GetScreenHeight()), x + 20, 152, 15, WHITE);
}
