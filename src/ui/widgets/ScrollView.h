#pragma once
#include "ui/widgets/Widget.h"

class ScrollView : public Widget {
private:
    float offset;
    float contentHeight;
public:
    ScrollView();
    void setContentHeight(float height);
    float getOffset() const;
    void resetScroll();
    void scrollToEnd();
    void begin() const;
    void end() const;
    void update() override;
    void draw() const override;
};
