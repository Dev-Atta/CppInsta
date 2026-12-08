#pragma once

class Account;

// keeps up to three signed in accounts and one of them is the current one
class Session {
private:
    static const int MAX_ACCOUNTS = 3;
    // only pointers because UserManager owns the accounts
    Account* accounts[MAX_ACCOUNTS];
    int count;
    int currentIndex;
public:
    Session();
    // returns false when three accounts are already signed in
    bool logIn(Account* account);
    // removes the current account and returns true when another one is still signed in
    bool logOut();
    void switchTo(int index);
    Account* getCurrent() const;
    int getCount() const;
    Account* getAt(int index) const;
    bool isFull() const;
};
