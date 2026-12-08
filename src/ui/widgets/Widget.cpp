#include "ui/widgets/Widget.h"

Widget::Widget(float x, float y, float width, float height) {
    bounds.x = x;
    bounds.y = y;
    bounds.width = width;
    bounds.height = height;
    hovered = false;
}

Widget::~Widget() {
}

void Widget::setBounds(float x, float y, float width, float height) {
    bounds.x = x;
    bounds.y = y;
    bounds.width = width;
    bounds.height = height;
}

Rectangle Widget::getBounds() const {return bounds;}

bool Widget::isHovered() const {return hovered;}

void Widget::update() {hovered = hitTest(GetMousePosition());}

bool Widget::hitTest(Vector2 point) const {return CheckCollisionPointRec(point, bounds);}
