#include "core/IdList.h"
#include "core/BinaryIO.h"

IdList::IdList() {
    capacity = 4;
    count = 0;
    ids = new int[capacity];
}

// deep copy so both lists have their own array
IdList::IdList(const IdList& other) {
    capacity = other.capacity;
    count = other.count;
    ids = new int[capacity];
    for (int i = 0; i < count; i++) {
        ids[i] = other.ids[i];
    }
}

IdList& IdList::operator=(const IdList& other) {
    if (this == &other) {
        return *this;
    }
    delete[] ids;
    capacity = other.capacity;
    count = other.count;
    ids = new int[capacity];
    for (int i = 0; i < count; i++) {
        ids[i] = other.ids[i];
    }
    return *this;
}

IdList::~IdList() {
    delete[] ids;
}

// makes a bigger array and copies everything over
void IdList::grow() {
    capacity = capacity * 2;
    int* bigger = new int[capacity];
    for (int i = 0; i < count; i++) {
        bigger[i] = ids[i];
    }
    delete[] ids;
    ids = bigger;
}

bool IdList::contains(int id) const {
    for (int i = 0; i < count; i++) {
        if (ids[i] == id) {
            return true;
        }
    }
    return false;
}

bool IdList::add(int id) {
    if (contains(id)) {
        return false;
    }
    if (count == capacity) {
        grow();
    }
    ids[count] = id;
    count++;
    return true;
}

bool IdList::remove(int id) {
    for (int i = 0; i < count; i++) {
        if (ids[i] == id) {
            // shift the rest left to close the gap
            for (int j = i; j < count - 1; j++) {
                ids[j] = ids[j + 1];
            }
            count--;
            return true;
        }
    }
    return false;
}

int IdList::getCount() const {
    return count;
}

int IdList::getAt(int index) const {
    if (index < 0 || index >= count) {
        return -1;
    }
    return ids[index];
}

void IdList::write(std::ostream& out) const {
    writeInt(out, count);
    for (int i = 0; i < count; i++) {
        writeInt(out, ids[i]);
    }
}

bool IdList::read(std::istream& in) {
    int total = 0;
    if (!readInt(in, total)) {
        return false;
    }
    if (total < 0 || total > 100000) {
        return false;
    }
    count = 0;
    for (int i = 0; i < total; i++) {
        int id = 0;
        if (!readInt(in, id)) {
            return false;
        }
        add(id);
    }
    return true;
}
