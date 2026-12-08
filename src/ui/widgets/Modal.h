#pragma once
#include <string>
#include "ui/widgets/Button.h"

//one Yes or No question on top of everything, the screen that opened it asks takeYes with its own id
class Modal {
private:
    bool open;
    int askId;
    int answeredId;
    bool yes;
    std::string text;
    Button yesButton;
    Button noButton;
    Rectangle getCard() const;
public:
    Modal();
    void ask(int id, const std::string& question);
    bool isOpen() const;

    //true one time when the answer to this question was Yes
    bool takeYes(int id);
    void update();
    void draw() const;
};
