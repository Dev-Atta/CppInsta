#include "core/Session.h"

Session::Session() {
    count = 0;
    currentIndex = -1;
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        accounts[i] = nullptr;
    }
}

bool Session::logIn(Account* account) {
    for (int i = 0; i < count; i++) {
        if (accounts[i] == account) {
            currentIndex = i;
            return true;
        }
    }
    if (count == MAX_ACCOUNTS) {
        return false;
    }
    accounts[count] = account;
    currentIndex = count;
    count++;
    return true;
}

bool Session::logOut() {
    if (currentIndex < 0) {
        return false;
    }
    for (int i = currentIndex; i < count - 1; i++) {
        accounts[i] = accounts[i + 1];
    }
    count--;
    accounts[count] = nullptr;
    if (count == 0) {
        currentIndex = -1;
        return false;
    }
    currentIndex = 0;
    return true;
}

void Session::switchTo(int index) {
    if (index >= 0 && index < count) {
        currentIndex = index;
    }
}

Account* Session::getCurrent() const {
    if (currentIndex < 0) {
        return nullptr;
    }
    return accounts[currentIndex];
}

int Session::getCount() const {
    return count;
}

Account* Session::getAt(int index) const {
    if (index < 0 || index >= count) {
        return nullptr;
    }
    return accounts[index];
}

bool Session::isFull() const {
    return count == MAX_ACCOUNTS;
}
