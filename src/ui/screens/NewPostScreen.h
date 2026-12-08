#pragma once
#include <string>
#include "ui/screens/Screen.h"
#include "ui/widgets/Label.h"
#include "ui/widgets/TextBox.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/Slider.h"
#include "ui/widgets/ScrollView.h"
#include "services/EditableImage.h"
#include "services/GrayscaleFilter.h"
#include "services/BrightnessFilter.h"
#include "services/ContrastFilter.h"
#include "services/BlurFilter.h"
#include "models/Post.h"

class NewPostScreen : public Screen {
private:
    int kind;
    ScrollView scroll;
    Button* kindButtons[6];
    Button* filterButtons[5];
    TextBox* optionBoxes[4];
    TextBox caption;
    TextBox mainText;
    TextBox titleBox;
    Slider slider;
    Button shareButton;
    Button rotateButton;
    Label filterLabel;
    Label strengthLabel;
    Label captionLabel;
    Label counterLabel;
    Label optionsLabel;
    Label messageLabel;

    // photo
    EditableImage editable;
    Texture2D preview;
    bool hasPreview;
    int selectedFilter;
    GrayscaleFilter grayscale;
    BrightnessFilter brightness;
    ContrastFilter contrast;
    BlurFilter blur;
    Rectangle dropZone;

    // carousel
    std::string carouselNames[5];
    int carouselCount;

    void layout();
    void place(Widget& widget, float& y, float height);
    void setKind(int newKind);
    void showMessage(const std::string& text, bool isError);
    void checkDroppedFiles();
    void loadPhoto(const std::string& path);
    void addCarouselPicture(const std::string& path);
    void refreshPreview();
    void rotatePicture();
    void applyFilter();
    void resetForm();
    void share();
    Post* makePhotoPost();
    Post* makeTextPost();
    Post* makeCarouselPost();
    Post* makePollPost();
    Post* makeLostPost();
    Post* makeNoticePost();
    bool canPostNotice() const;
    bool isChipVisible(int index) const;
public:
    NewPostScreen(AppContext* context);
    ~NewPostScreen() override;
    void update() override;
    void draw() const override;
};
