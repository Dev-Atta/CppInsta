#pragma once
#include "raylib.h"

class Widget {
protected:
    Rectangle bounds;
    bool hovered;
public:
    Widget(float x, float y, float width, float height);

    //virtual so children are deleted correctly
    virtual ~Widget();

    void setBounds(float x, float y, float width, float height);
    Rectangle getBounds() const;
    bool isHovered() const;

    virtual void update();

    //= 0 means every child must write its own draw
    virtual void draw() const = 0;

    //virtual so a widget with a different shape can change it
    virtual bool hitTest(Vector2 point) const;
};
