#pragma once
#include <string>
#include "core/Serializable.h"
#include "core/Time.h"

enum TargetKind {
    TARGET_POST = 1,
    TARGET_PROFILE = 2,
    TARGET_CHAT = 3
};

// notification par tap ho to kahan jana hai model screen nahi khol sakta is liye sirf jagah batata hai
struct Target {
    int kind;
    int id;
};

// each kind of notification has its own text and target
class Notification : public Serializable {
private:
    int id;
    int recipientId;
    int actorId;
    int targetId;
    Time createdAt;
    bool seen;
public:
    Notification();
    void setBasics(int newId, int newRecipientId, int newActorId, int newTargetId, Time created);
    int getId() const;
    int getRecipientId() const;
    int getActorId() const;
    int getTargetId() const;
    Time getCreatedAt() const;
    bool isRead() const;
    void markRead();
    virtual int getKindTag() const = 0;
    virtual std::string getText(const std::string& actorName) const = 0;
    virtual Target getTarget() const = 0;
    void write(std::ostream& out) const override;
    bool read(std::istream& in) override;
};
