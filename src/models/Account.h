#pragma once
#include <string>
#include <ostream>
#include "core/Serializable.h"
#include "core/Time.h"

// abstract hai is liye sirf student faculty society account aur admin ke objects bante hain
class Account : public Serializable {
private:
    int id;
    std::string username;
    std::string displayName;
    int passwordHash;
    Time createdAt;
    bool privateAccount;
    std::string bio;
    int lastPostDay;
    int streak;
public:
    Account();
    void setBasics(int newId, const std::string& newUsername, const std::string& newDisplayName, int newHash, Time created);
    int getId() const;
    const std::string& getUsername() const;
    const std::string& getDisplayName() const;
    int getPasswordHash() const;
    Time getCreatedAt() const;
    bool checkPassword(const std::string& password) const;
    static int hashPassword(const std::string& password);

    // every account type fills these in differently
    virtual int getTypeTag() const = 0;
    virtual std::string getTypeName() const = 0;
    virtual bool setExtra(const std::string& value) = 0;
    virtual std::string getExtra() const = 0;
    virtual bool canPostNotice() const;
    virtual bool canDeleteAnyPost() const;
    bool isPrivate() const;
    void setPrivate(bool value);
    const std::string& getBio() const;
    bool setBio(const std::string& text);
    bool setDisplayName(const std::string& name);

    // posting streak matlab lagatar kitne din kam az kam ek post hui
    int getStreak() const;
    void recordPost(Time when);

    // only society accounts have members so the others use these defaults
    virtual bool supportsMembers() const;
    virtual bool join(int userId);
    virtual bool leave(int userId);
    virtual bool isMember(int userId) const;
    virtual int getMemberCount() const;

    // private account ka ek hi rule hai blocked banda kabhi nahi dekh sakta aur private account ke liye approved follower zaroori hai
    bool allowsViewer(bool approvedFollower, bool blocked) const;

    void write(std::ostream& out) const override;
    bool read(std::istream& in) override;
};

// one line per account for the users index file
std::ostream& operator<<(std::ostream& out, const Account& account);
