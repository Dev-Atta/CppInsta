#pragma once
#include <istream>
#include <ostream>

class Serializable {
public:
    virtual ~Serializable();
    virtual void write(std::ostream& out) const = 0;
    virtual bool read(std::istream& in) = 0;
};
