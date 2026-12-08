#include "ui/screens/NewPostScreen.h"
#include "ui/screens/ScreenManager.h"
#include "services/PostManager.h"
#include "services/ImageStore.h"
#include "services/PostFactory.h"
#include "models/CarouselPost.h"
#include "services/UserManager.h"
#include "models/Account.h"
#include "core/Session.h"
#include "core/DrawHelper.h"
#include "core/Theme.h"

const char* KIND_NAMES[6] = {"Photo", "Text", "Album", "Poll", "Notice", "Lost"};
const char* FILTER_NAMES[5] = {"None", "B&W", "Bright", "Contrast", "Blur"};

NewPostScreen::NewPostScreen(AppContext* context) : Screen(context, false),
    caption("Write a caption...", 150, false),
    mainText("", 200, false),
    titleBox("Notice title", 50, false),
    shareButton("Share", true),
    rotateButton("Rotate", false),
    filterLabel("Filter", 15, LABEL_MUTED),
    strengthLabel("Strength", 15, LABEL_MUTED),
    captionLabel("Caption", 15, LABEL_MUTED),
    counterLabel("", 14, LABEL_MUTED),
    optionsLabel("Poll options (2 to 4)", 15, LABEL_MUTED),
    messageLabel("", 15, LABEL_ERROR) {
    for (int i = 0; i < 6; i++) {
        kindButtons[i] = new Button(KIND_NAMES[i], false);
    }
    for (int i = 0; i < 5; i++) {
        filterButtons[i] = new Button(FILTER_NAMES[i], false);
    }
    for (int i = 0; i < 4; i++) {
        optionBoxes[i] = new TextBox("Option", 40, false);
    }
    hasPreview = false;
    selectedFilter = 0;
    carouselCount = 0;
    dropZone = Rectangle{0, 0, 0, 0};
    preview = Texture2D{0, 0, 0, 0, 0};
    setKind(POST_PHOTO);
}

NewPostScreen::~NewPostScreen() {
    if (hasPreview) {
        UnloadTexture(preview);
    }
    for (int i = 0; i < 6; i++) {
        delete kindButtons[i];
    }
    for (int i = 0; i < 5; i++) {
        delete filterButtons[i];
    }
    for (int i = 0; i < 4; i++) {
        delete optionBoxes[i];
    }
}

// the Notice chip is only for accounts that may post notices
bool NewPostScreen::isChipVisible(int index) const {
    return index != 4 || canPostNotice();
}

bool NewPostScreen::canPostNotice() const {
    return ctx->session->getCurrent()->canPostNotice();
}

void NewPostScreen::showMessage(const std::string& text, bool isError) {
    messageLabel.setText(text);
    if (isError) {
        messageLabel.setStyle(LABEL_ERROR);
    } else {
        messageLabel.setStyle(LABEL_SUCCESS);
    }
}

// the kind numbers are the same ones used in the PostKind enum
void NewPostScreen::setKind(int newKind) {
    kind = newKind;
    for (int i = 0; i < 6; i++) {
        kindButtons[i]->setPrimary(i + 1 == kind);
    }
    titleBox.setPlaceholder("Notice title");
    if (kind == POST_LOST_FOUND) {
        titleBox.setPlaceholder("Where was it lost or found?");
        mainText.setPlaceholder("What was lost or found?");
    } else if (kind == POST_TEXT) {
        mainText.setPlaceholder("What is on your mind?");
    } else if (kind == POST_POLL) {
        mainText.setPlaceholder("Ask a question");
    } else {
        mainText.setPlaceholder("Write the notice");
    }
    showMessage("", true);
}

void NewPostScreen::place(Widget& widget, float& y, float height) {
    widget.setBounds(colX + 16, y, colWidth - 32, height);
    y += height + 10;
}

// puts every widget of the chosen kind below the one before it
void NewPostScreen::layout() {
    scroll.setBounds(colX, TOP_BAR_HEIGHT, colWidth, colHeight - TOP_BAR_HEIGHT - bottomInset);
    float y = TOP_BAR_HEIGHT + 12 - scroll.getOffset();
    float startY = y;

    int chips = 5;
    if (canPostNotice()) {
        chips = 6;
    }
    float gap = 6;
    float chipWidth = (colWidth - 32 - gap * (chips - 1)) / chips;
    int slot = 0;
    for (int i = 0; i < 6; i++) {
        if (isChipVisible(i)) {
            kindButtons[i]->setBounds(colX + 16 + slot * (chipWidth + gap), y, chipWidth, 36);
            slot++;
        }
    }
    y += 50;

    if (kind == POST_PHOTO) {
        float side = colWidth - 32;
        dropZone = Rectangle{colX + 16, y, side, side};
        y += side + 12;
        place(rotateButton, y, 40);
        place(filterLabel, y, 15);
        float filterWidth = (colWidth - 32 - gap * 4) / 5;
        for (int i = 0; i < 5; i++) {
            filterButtons[i]->setBounds(colX + 16 + i * (filterWidth + gap), y, filterWidth, 34);
        }
        y += 46;
        place(strengthLabel, y, 15);
        place(slider, y, 24);
    } else if (kind == POST_TEXT) {
        place(mainText, y, 48);
        counterLabel.setBounds(colX + 16, y - 4, colWidth - 32, 14);
        y += 18;
    } else if (kind == POST_CAROUSEL) {
        float side = colWidth - 32;
        dropZone = Rectangle{colX + 16, y, side, 140};
        y += 152;
        place(rotateButton, y, 40);
    } else if (kind == POST_POLL) {
        place(mainText, y, 48);
        place(optionsLabel, y, 15);
        for (int i = 0; i < 4; i++) {
            place(*optionBoxes[i], y, 44);
        }
    } else {
        // notices and lost items both use a short line and a longer one
        place(titleBox, y, 48);
        place(mainText, y, 48);
    }

    if (kind == POST_PHOTO || kind == POST_CAROUSEL) {
        place(captionLabel, y, 15);
        place(caption, y, 48);
    }
    place(messageLabel, y, 15);
    place(shareButton, y, 48);
    scroll.setContentHeight(y - startY + 24);
}

// raylib keeps a list of the files dropped on the window this frame
void NewPostScreen::checkDroppedFiles() {
    if (!IsFileDropped()) {
        return;
    }
    FilePathList files = LoadDroppedFiles();
    if (kind == POST_PHOTO && files.count > 0) {
        loadPhoto(files.paths[0]);
    } else if (kind == POST_CAROUSEL) {
        for (unsigned int i = 0; i < files.count; i++) {
            addCarouselPicture(files.paths[i]);
        }
    }
    UnloadDroppedFiles(files);
}

void NewPostScreen::loadPhoto(const std::string& path) {
    if (!editable.load(path)) {
        showMessage("Could not open that picture", true);
        return;
    }
    selectedFilter = 0;
    refreshPreview();
    showMessage("", true);
}

// a photo rotates in memory and an album rotates the picture that was added last
void NewPostScreen::rotatePicture() {
    if (kind == POST_PHOTO) {
        if (!editable.isLoaded()) {
            showMessage("Add a picture first", true);
            return;
        }
        editable.rotateClockwise();
        applyFilter();
        return;
    }
    if (carouselCount == 0) {
        showMessage("Add a picture first", true);
        return;
    }
    if (!ctx->images->rotateImage(carouselNames[carouselCount - 1])) {
        showMessage("Could not rotate the picture", true);
    }
}

void NewPostScreen::addCarouselPicture(const std::string& path) {
    if (carouselCount == CarouselPost::MAX_IMAGES) {
        showMessage("An album holds 5 pictures", true);
        return;
    }
    EditableImage picture;
    if (!picture.load(path)) {
        showMessage("Could not open that picture", true);
        return;
    }
    std::string name = ctx->images->saveImage(picture.getImage());
    if (name.empty()) {
        showMessage("Could not save the picture", true);
        return;
    }
    carouselNames[carouselCount] = name;
    carouselCount++;
    showMessage("", true);
}

// the texture is made again because a filter can change the pixel format
void NewPostScreen::refreshPreview() {
    if (hasPreview) {
        UnloadTexture(preview);
    }
    preview = LoadTextureFromImage(editable.getImage());
    hasPreview = true;
}

void NewPostScreen::applyFilter() {
    if (!editable.isLoaded()) {
        return;
    }
    if (selectedFilter == 0) {
        editable.removeFilter();
    } else if (selectedFilter == 1) {
        editable.applyFilter(grayscale);
    } else if (selectedFilter == 2) {
        editable.applyFilter(brightness.setStrength(slider.getValue()));
    } else if (selectedFilter == 3) {
        editable.applyFilter(contrast.setStrength(slider.getValue()));
    } else {
        editable.applyFilter(blur.setStrength(slider.getValue()));
    }
    refreshPreview();
}

Post* NewPostScreen::makePhotoPost() {
    if (!editable.isLoaded()) {
        showMessage("Drop a picture on the window first", true);
        return nullptr;
    }
    std::string name = ctx->images->saveImage(editable.getImage());
    if (name.empty()) {
        showMessage("Could not save the picture", true);
        return nullptr;
    }
    return PostFactory::createPhoto(name, caption.getText());
}

Post* NewPostScreen::makeTextPost() {
    Post* post = PostFactory::createText(mainText.getText());
    if (post == nullptr) {
        showMessage("Write something first (200 characters at most)", true);
    }
    return post;
}

Post* NewPostScreen::makeCarouselPost() {
    Post* post = PostFactory::createCarousel(carouselNames, carouselCount, caption.getText());
    if (post == nullptr) {
        showMessage("Drop at least one picture on the window", true);
    }
    return post;
}

Post* NewPostScreen::makePollPost() {
    std::string options[4];
    for (int i = 0; i < 4; i++) {
        options[i] = optionBoxes[i]->getText();
    }
    Post* post = PostFactory::createPoll(mainText.getText(), options, 4);
    if (post == nullptr) {
        showMessage("A poll needs a question and at least 2 options", true);
    }
    return post;
}

Post* NewPostScreen::makeLostPost() {
    Post* post = PostFactory::createLostFound(mainText.getText(), titleBox.getText());
    if (post == nullptr) {
        showMessage("Write what it is and where (60 characters each)", true);
    }
    return post;
}

Post* NewPostScreen::makeNoticePost() {
    Post* post = PostFactory::createNotice(titleBox.getText(), mainText.getText());
    if (post == nullptr) {
        showMessage("A notice needs a title and some text", true);
    }
    return post;
}

void NewPostScreen::resetForm() {
    caption.clear();
    mainText.clear();
    titleBox.clear();
    for (int i = 0; i < 4; i++) {
        optionBoxes[i]->clear();
    }
    editable = EditableImage();
    if (hasPreview) {
        UnloadTexture(preview);
        hasPreview = false;
    }
    selectedFilter = 0;
    carouselCount = 0;
}

void NewPostScreen::share() {
    Post* post = nullptr;
    if (kind == POST_PHOTO) {
        post = makePhotoPost();
    } else if (kind == POST_TEXT) {
        post = makeTextPost();
    } else if (kind == POST_CAROUSEL) {
        post = makeCarouselPost();
    } else if (kind == POST_POLL) {
        post = makePollPost();
    } else if (kind == POST_LOST_FOUND) {
        post = makeLostPost();
    } else {
        post = makeNoticePost();
    }
    if (post == nullptr) {
        return;
    }
    post->setBasics(ctx->posts->nextId(), ctx->session->getCurrent()->getId(), Time::now());
    // a post counts for the posting streak
    ctx->session->getCurrent()->recordPost(post->getCreatedAt());
    ctx->users->save();
    if (!ctx->posts->publishPost(post)) {
        showMessage("Posted but could not save to the file", true);
        return;
    }
    resetForm();
    showMessage("", true);
    ctx->requestedTab = 0;
}

void NewPostScreen::update() {
    layout();
    scroll.update();
    checkDroppedFiles();

    for (int i = 0; i < 6; i++) {
        if (!isChipVisible(i)) {
            continue;
        }
        kindButtons[i]->update();
        if (kindButtons[i]->wasClicked()) {
            setKind(i + 1);
        }
    }

    if (kind == POST_PHOTO) {
        for (int i = 0; i < 5; i++) {
            filterButtons[i]->setPrimary(i == selectedFilter);
            filterButtons[i]->update();
            if (filterButtons[i]->wasClicked()) {
                selectedFilter = i;
                applyFilter();
            }
        }
        slider.update();
        if (slider.wasChanged()) {
            applyFilter();
        }
    }
    if (kind == POST_TEXT) {
        mainText.update();
        counterLabel.setText(std::to_string(mainText.getText().size()) + "/200");
    }
    if (kind == POST_POLL) {
        mainText.update();
        for (int i = 0; i < 4; i++) {
            optionBoxes[i]->update();
        }
    }
    if (kind == POST_NOTICE || kind == POST_LOST_FOUND) {
        titleBox.update();
        mainText.update();
    }
    if (kind == POST_PHOTO || kind == POST_CAROUSEL) {
        caption.update();
        rotateButton.update();
        if (rotateButton.wasClicked()) {
            rotatePicture();
        }
    }
    shareButton.update();
    if (shareButton.wasClicked()) {
        share();
    }
}

void NewPostScreen::draw() const {
    drawBackground();
    scroll.begin();
    for (int i = 0; i < 6; i++) {
        if (isChipVisible(i)) {
            kindButtons[i]->draw();
        }
    }

    if (kind == POST_PHOTO) {
        if (hasPreview) {
            drawPicture(preview, dropZone);
        } else {
            DrawRectangleRounded(dropZone, 0.05f, 8, Theme::get().subtleBackground());
            DrawRectangleRoundedLinesEx(dropZone, 0.05f, 8, 2, Theme::get().border());
            std::string hint = "Drag a picture onto this window";
            drawLabel(hint, dropZone.x + (dropZone.width - measureLabel(hint, 17)) / 2, dropZone.y + dropZone.height / 2 - 8, 17, Theme::get().secondaryText());
        }
        filterLabel.draw();
        for (int i = 0; i < 5; i++) {
            filterButtons[i]->draw();
        }
        strengthLabel.draw();
        slider.draw();
    } else if (kind == POST_TEXT) {
        mainText.draw();
        counterLabel.draw();
    } else if (kind == POST_CAROUSEL) {
        DrawRectangleRounded(dropZone, 0.1f, 8, Theme::get().subtleBackground());
        DrawRectangleRoundedLinesEx(dropZone, 0.1f, 8, 2, Theme::get().border());
        std::string hint = "Drag up to 5 pictures here (" + std::to_string(carouselCount) + "/5)";
        drawLabel(hint, dropZone.x + 12, dropZone.y + 10, 16, Theme::get().secondaryText());
        // small previews of the pictures added so far
        float thumb = (dropZone.width - 24 - 4 * 8) / 5;
        for (int i = 0; i < carouselCount; i++) {
            Rectangle area = {dropZone.x + 12 + i * (thumb + 8), dropZone.y + 44, thumb, thumb};
            drawPicture(ctx->images->getTexture(carouselNames[i]), area);
        }
    } else if (kind == POST_POLL) {
        mainText.draw();
        optionsLabel.draw();
        for (int i = 0; i < 4; i++) {
            optionBoxes[i]->draw();
        }
    } else {
        titleBox.draw();
        mainText.draw();
    }
    if (kind == POST_PHOTO || kind == POST_CAROUSEL) {
        rotateButton.draw();
        captionLabel.draw();
        caption.draw();
    }
    messageLabel.draw();
    shareButton.draw();
    scroll.end();
    scroll.draw();
    drawTopBar("New post");
}
