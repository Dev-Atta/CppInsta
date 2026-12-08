#pragma once
#include <string>
#include "core/Serializable.h"
#include "core/Time.h"
#include "core/DrawContext.h"

enum MessageStatus {
    MESSAGE_SENT = 1,
    MESSAGE_DELIVERED = 2,
    MESSAGE_SEEN = 3
};

// message draws the bubble and the status line and children draw what is inside the bubble
class Message : public Serializable {
private:
    int id;
    int chatId;
    int senderId;
    Time sentAt;
    int status;
public:
    Message();
    void setBasics(int newId, int newChatId, int newSenderId, Time sent);
    int getId() const;
    int getChatId() const;
    int getSenderId() const;
    Time getSentAt() const;
    int getStatus() const;

    // status sirf aage jata hai pehle sent phir delivered phir seen
    bool advanceStatus(int newStatus);

    virtual int getKindTag() const = 0;
    virtual std::string getPreview() const = 0;
    virtual float getBubbleWidth(float maxWidth) const = 0;
    virtual float getBubbleHeight(float maxWidth) const = 0;
    virtual void drawBubble(const DrawContext& ctx, Rectangle area, bool mine) const = 0;

    float getHeight(float width) const;
    float draw(const DrawContext& ctx, float y, bool mine) const;
    void write(std::ostream& out) const override;
    bool read(std::istream& in) override;
};
