#pragma once
#include "core/Serializable.h"

// owns the ids array so it needs the rule of three
class IdList : public Serializable {
private:
    int* ids;
    int count;
    int capacity;
    void grow();
public:
    IdList();
    IdList(const IdList& other);
    IdList& operator=(const IdList& other);
    ~IdList() override;
    bool contains(int id) const;
    bool add(int id);
    bool remove(int id);
    int getCount() const;
    int getAt(int index) const;
    void write(std::ostream& out) const override;
    bool read(std::istream& in) override;
};
