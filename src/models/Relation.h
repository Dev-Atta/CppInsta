#pragma once
#include "core/Serializable.h"

enum RelationType {
    REL_FOLLOW = 1,
    REL_BLOCK = 2,
    REL_MUTE = 3,
    REL_RESTRICT = 4
};

enum RelationStatus {
    STATUS_PENDING = 1,
    STATUS_ACCEPTED = 2,
    STATUS_DECLINED = 3
};

// one line on the friendship chart that says what one user does to another
class Relation : public Serializable {
private:
    int fromId;
    int toId;
    int type;
    int status;
public:
    Relation();
    Relation(int from, int to, int relationType, int relationStatus);
    int getFromId() const;
    int getToId() const;
    int getType() const;
    int getStatus() const;

    // status badalne ke sirf yehi do tareeqay hain aur dono sirf pending se kaam karte hain
    bool accept();
    bool decline();
    void write(std::ostream& out) const override;
    bool read(std::istream& in) override;
};
