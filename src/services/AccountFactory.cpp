#include "services/AccountFactory.h"
#include "models/Student.h"
#include "models/Faculty.h"
#include "models/SocietyAccount.h"
#include "models/Admin.h"
#include "models/Bot.h"

Account* AccountFactory::create(int tag) {
    if (tag == 1) {
        return new Student();
    }
    if (tag == 2) {
        return new Faculty();
    }
    if (tag == 3) {
        return new SocietyAccount();
    }
    if (tag == 4) {
        return new Admin();
    }
    if (tag == 5) {
        return new Bot();
    }
    return nullptr;
}
