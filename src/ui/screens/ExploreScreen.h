#pragma once
#include "ui/screens/Screen.h"
#include "ui/widgets/ScrollView.h"
#include "ui/widgets/TextBox.h"
#include "ui/widgets/Button.h"
#include "models/Post.h"
#include "services/MostLiked.h"

// a three column grid of everything the viewer is allowed to see, or search results when something is typed
class ExploreScreen : public Screen {
private:
    static const int MAX_PEOPLE = 10;
    static const int MAX_POSTS = 20;
    ScrollView scroll;
    MostLiked mostLiked;
    TextBox searchBox;
    Button campusButton;

    // the posts are only borrowed from PostManager
    Post** tiles;
    int tileCount;
    int capacity;

    // search results: ids of people and borrowed posts
    int peopleIds[MAX_PEOPLE];
    int peopleCount;
    Post* postResults[MAX_POSTS];
    int postCount;
    bool searching() const;
    void fillTiles();
    void fillResults();
    float getTileSize() const;
    float getGridTop() const;
    DrawContext makeContext(float size) const;
    void updateGrid();
    void updateResults();
    void drawGrid() const;
    void drawResults() const;

    // private and never written so a screen cannot be copied
    ExploreScreen(const ExploreScreen& other);
    ExploreScreen& operator=(const ExploreScreen& other);
public:
    ExploreScreen(AppContext* context);
    ~ExploreScreen() override;
    void update() override;
    void draw() const override;
};
