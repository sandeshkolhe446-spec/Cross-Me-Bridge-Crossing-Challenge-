#ifndef PERSON_H
#define PERSON_H

#define MAX_NAME_LEN 50

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    int isHeavy; /* 0 = Normal (5% bridge damage), 1 = Heavy (50% bridge damage) */
} Person;

static inline int person_damage(const Person *p) {
    return p->isHeavy ? 50 : 5;
}

static inline const char *person_weight_label(const Person *p) {
    return p->isHeavy ? "HEAVY (50%)" : "NORMAL (5%)";
}

#endif /* PERSON_H */
