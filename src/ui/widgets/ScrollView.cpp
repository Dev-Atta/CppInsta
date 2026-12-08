#include "ui/widgets/ScrollView.h"
#include "core/Theme.h"

ScrollView::ScrollView() : Widget(0, 0, 0, 0) {
    offset = 0;
    contentHeight = 0;
}

void ScrollView::setContentHeight(float height) {contentHeight = height;}

float ScrollView::getOffset() const {return offset;}

void ScrollView::resetScroll() {offset = 0;}

//scissor mode cuts off anything drawn outside the view
//update() keeps the offset inside the content so a huge number means the very end
void ScrollView::scrollToEnd() {offset = 1000000;}

void ScrollView::begin() const {BeginScissorMode((int)bounds.x, (int)bounds.y, (int)bounds.width, (int)bounds.height);}

void ScrollView::end() const {EndScissorMode();}

void ScrollView::update() {
    Widget::update();
    if (hovered) {
        offset -= GetMouseWheelMove() * 60;
    }
    float maxOffset = contentHeight - bounds.height;
    if (maxOffset < 0) {
        maxOffset = 0;
    }
    if (offset > maxOffset) {
        offset = maxOffset;
    }
    if (offset < 0) {
        offset = 0;
    }
}

//a thin bar on the right shows where we are in the list
void ScrollView::draw() const {
    if (contentHeight <= bounds.height) {
        return;
    }
    float maxOffset = contentHeight - bounds.height;
    float thumbHeight = bounds.height * bounds.height / contentHeight;
    float thumbY = bounds.y + offset / maxOffset * (bounds.height - thumbHeight);
    DrawRectangleRounded(Rectangle{bounds.x + bounds.width - 6, thumbY, 4, thumbHeight}, 1, 4, Theme::get().border());
}
