#include "services/DeletePostAction.h"

DeletePostAction::DeletePostAction(PostManager* postManager, int id) {
    posts = postManager;
    postId = id;
}

void DeletePostAction::execute() {
    Post* post = posts->findById(postId);
    if (post != nullptr) {
        post->setHidden(true);
    }
}

void DeletePostAction::undo() {
    Post* post = posts->findById(postId);
    if (post != nullptr) {
        post->setHidden(false);
    }
}

void DeletePostAction::commit() {posts->removePost(postId);}
