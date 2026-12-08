#include "services/UserManager.h"
#include "services/AccountFactory.h"
#include "services/FileManager.h"
#include "services/TextFiles.h"
#include <fstream>

UserManager::UserManager() {
    capacity = 8;
    count = 0;
    accounts = new Account*[capacity];
    damaged = false;
    bus = nullptr;
}

UserManager::~UserManager() {
    clear();
    delete[] accounts;
}

void UserManager::grow() {
    capacity = capacity * 2;
    Account** bigger = new Account*[capacity];
    for (int i = 0; i < count; i++) {
        bigger[i] = accounts[i];
    }
    delete[] accounts;
    accounts = bigger;
}

void UserManager::add(Account* account) {
    if (count == capacity) {
        grow();
    }
    accounts[count] = account;
    count++;
}

int UserManager::nextId() const {
    int biggest = 0;
    for (int i = 0; i < count; i++) {
        if (accounts[i]->getId() > biggest) {biggest = accounts[i]->getId();}
    }
    return biggest + 1;
}

int UserManager::getCount() const {return count;}

Account* UserManager::getAt(int index) const {
    if (index < 0 || index >= count) {
        return nullptr;
    }
    return accounts[index];
}

Account* UserManager::findById(int id) const {
    for (int i = 0; i < count; i++) {
        if (accounts[i]->getId() == id) {return accounts[i];}
    }
    return nullptr;
}

Account* UserManager::findByUsername(const std::string& username) const {
    for (int i = 0; i < count; i++) {
        if (accounts[i]->getUsername() == username) {return accounts[i];}
    }
    return nullptr;
}

//3 to 20 characters and only a-z 0-9 and _
bool UserManager::validUsername(const std::string& username) const {
    if (username.size() < 3 || username.size() > 20) {return false;}
    for (size_t i = 0; i < username.size(); i++) {
        char c = username[i];
        bool letter = c >= 'a' && c <= 'z';
        bool digit = c >= '0' && c <= '9';
        if (!letter && !digit && c != '_') {
            return false;
        }
    }
    return true;
}

//24i-0001 and 24I-0001 are the same roll number
bool UserManager::sameRoll(const std::string& a, const std::string& b) const {
    if (a.size() != b.size()) {return false;}
    for (size_t i = 0; i < a.size(); i++) {
        char x = a[i];
        char y = b[i];
        if (x == 'I') {
            x = 'i';
        }
        if (y == 'I') {
            y = 'i';
        }
        if (x != y) {
            return false;
        }
    }
    return true;
}

Account* UserManager::signUp(int typeTag, const std::string& username, const std::string& displayName, const std::string& password, const std::string& extra) {
    if (!validUsername(username)) {
        lastError = "Username: 3-20 letters, digits or _ (lowercase)";
        return nullptr;
    }
    if (findByUsername(username) != nullptr) {
        lastError = "That username is already taken";
        return nullptr;
    }
    bool hasLetter = false;
    for (size_t i = 0; i < displayName.size(); i++) {
        if (displayName[i] != ' ') {
            hasLetter = true;
        }
    }
    if (!hasLetter || displayName.size() > 30) {
        lastError = "Name must be 1-30 characters";
        return nullptr;
    }
    if (password.size() < 6) {
        lastError = "Password must be at least 6 characters";
        return nullptr;
    }
    Account* account = AccountFactory::create(typeTag);
    if (account == nullptr) {
        lastError = "Unknown account type";
        return nullptr;
    }
    if (!account->setExtra(extra)) {
        if (typeTag == 1) {
            lastError = "Roll number must look like 24i-0001";
        } else {
            lastError = "Please fill in the last box";
        }
        delete account;
        return nullptr;
    }
    if (typeTag == 1) {
        for (int i = 0; i < count; i++) {
            if (accounts[i]->getTypeTag() == 1 && sameRoll(accounts[i]->getExtra(), extra)) {
                lastError = "That roll number is already registered";
                delete account;
                return nullptr;
            }
        }
    }
    account->setBasics(nextId(), username, displayName, Account::hashPassword(password), Time::now());
    add(account);
    return account;
}

Account* UserManager::login(const std::string& username, const std::string& password) {
    Account* account = findByUsername(username);
    //the practice bot is not a real login
    if (account == nullptr || account->getTypeTag() == 5 || !account->checkPassword(password)) {
        lastError = "Wrong username or password";
        return nullptr;
    }
    return account;
}

//the built in admin is made the first time the app runs
void UserManager::ensureAdmin() {
    for (int i = 0; i < count; i++) {
        if (accounts[i]->getTypeTag() == 4) {return;}
    }
    signUp(4, "admin", "Administrator", "admin123", "");
}

void UserManager::ensureBot() {
    for (int i = 0; i < count; i++) {
        if (accounts[i]->getTypeTag() == 5) {return;}
    }
    Account* bot = AccountFactory::create(5);
    bot->setBasics(nextId(), "partner", "Practice Partner", 0, Time::now());
    add(bot);
}

void UserManager::setBus(EventBus* newBus) {bus = newBus;}

bool UserManager::deleteAccount(int userId) {
    int index = -1;
    for (int i = 0; i < count; i++) {
        if (accounts[i]->getId() == userId) {index = i;}
    }
    if (index == -1 || accounts[index]->getTypeTag() == 4 || accounts[index]->getTypeTag() == 5) {return false;}
    if (bus != nullptr) {
        Event event = {EVENT_ACCOUNT_DELETED, userId, 0, 0, Time::now()};
        bus->publish(event);
    }
    //a society forgets the user as a member
    for (int i = 0; i < count; i++) {
        accounts[i]->leave(userId);
    }
    delete accounts[index];
    for (int i = index; i < count - 1; i++) {
        accounts[i] = accounts[i + 1];
    }
    count--;
    return save();
}

const std::string& UserManager::getLastError() const {return lastError;}

bool UserManager::isDamaged() const {return damaged;}

bool UserManager::save() {
    //a damaged file is never overwritten
    if (damaged) {
        return false;
    }
    std::string tempPath = FileManager::dataPath("users.tmp");
    std::ofstream out(tempPath, std::ios::binary);
    if (!out) {
        lastError = "Could not write users.dat";
        return false;
    }
    FileManager::writeHeader(out, count);
    for (int i = 0; i < count; i++) {
        FileManager::writeRecord(out, accounts[i]->getTypeTag(), *accounts[i]);
    }
    out.close();
    if (!out) {
        lastError = "Could not write users.dat";
        return false;
    }
    FileManager::replaceFile(tempPath, FileManager::dataPath("users.dat"));
    return writeUsersIndex(*this);
}

bool UserManager::load() {
    clear();
    std::string path = FileManager::dataPath("users.dat");
    if (!FileManager::exists(path)) {return true;}
    std::ifstream in(path, std::ios::binary);
    int total = 0;
    bool ok = in && FileManager::readHeader(in, total);
    for (int i = 0; ok && i < total; i++) {
        int tag = 0;
        int size = 0;
        ok = FileManager::readRecordHead(in, tag, size);
        if (!ok) {
            break;
        }
        std::streampos start = in.tellg();
        Account* account = AccountFactory::create(tag);
        if (account == nullptr) {
            ok = false;
            break;
        }
        add(account);
        ok = account->read(in) && FileManager::sizeMatches(in, start, size);
    }
    if (!ok) {
        clear();
        damaged = true;
        lastError = "users.dat is damaged";
        return false;
    }
    return true;
}

//used when the user chooses to start fresh after a damaged file
void UserManager::startEmpty() {
    FileManager::moveAside(FileManager::dataPath("users.dat"));
    clear();
    damaged = false;
}

void UserManager::clear() {
    for (int i = 0; i < count; i++) {
        delete accounts[i];
    }
    count = 0;
}
