#pragma once
#include <string>
#include "models/Account.h"
#include "core/EventBus.h"

class UserManager {
private:
    //OWNS every account in accounts[] and deletes them
    Account** accounts;
    int count;
    int capacity;
    bool damaged;
    EventBus* bus;
    std::string lastError;
    void grow();
    void add(Account* account);
    int nextId() const;
    bool validUsername(const std::string& username) const;
    bool sameRoll(const std::string& a, const std::string& b) const;

    //private and never written so a manager cannot be copied
    UserManager(const UserManager& other);
    UserManager& operator=(const UserManager& other);
public:
    UserManager();
    ~UserManager();
    int getCount() const;
    Account* getAt(int index) const;
    Account* findById(int id) const;
    Account* findByUsername(const std::string& username) const;
    Account* signUp(int typeTag, const std::string& username, const std::string& displayName, const std::string& password, const std::string& extra);
    Account* login(const std::string& username, const std::string& password);
    void ensureAdmin();
    void ensureBot();
    void setBus(EventBus* newBus);

    //announces the deletion so every manager cleans up, then removes the account itself
    bool deleteAccount(int userId);
    const std::string& getLastError() const;
    bool isDamaged() const;
    bool save();
    bool load();
    void startEmpty();
    void clear();
};
