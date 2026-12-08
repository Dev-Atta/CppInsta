#pragma once
#include "core/Action.h"
#include "services/PostManager.h"

class DeletePostAction : public Action {
private:
    PostManager* posts;
    int postId;
public:
    DeletePostAction(PostManager* postManager, int id);

    //hides the post but does not delete it yet
    void execute() override;
    void undo() override;

    //really deletes the post when the undo time is over
    void commit() override;
};
