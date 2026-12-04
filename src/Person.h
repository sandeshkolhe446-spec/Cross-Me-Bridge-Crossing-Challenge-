#ifndef PERSON_H
#define PERSON_H

#include <string>

struct Person {
    int id;
    std::string name;
    bool isHeavy; // false = Normal (5% bridge damage), true = Heavy (50% bridge damage)

    Person() : id(0), name(""), isHeavy(false) {}
    Person(int id, const std::string& name, bool isHeavy)
        : id(id), name(name), isHeavy(isHeavy) {}

    int damage() const {
        return isHeavy ? 50 : 5;
    }

    std::string weightLabel() const {
        return isHeavy ? "HEAVY (50%)" : "NORMAL (5%)";
    }
};

#endif // PERSON_H
