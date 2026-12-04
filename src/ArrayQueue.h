#ifndef ARRAY_QUEUE_H
#define ARRAY_QUEUE_H

#include "Person.h"

#define QUEUE_MAX_CAPACITY 50

typedef struct {
    Person data[QUEUE_MAX_CAPACITY];
    int frontIdx;
    int rearIdx;
    int count;
} ArrayQueue;

void queue_init(ArrayQueue *q);
int queue_is_empty(const ArrayQueue *q);
int queue_is_full(const ArrayQueue *q);
int queue_size(const ArrayQueue *q);
void queue_clear(ArrayQueue *q);
int queue_enqueue(ArrayQueue *q, Person p);
int queue_dequeue(ArrayQueue *q, Person *out);
int queue_peek(const ArrayQueue *q, Person *out);
int queue_contains_id(const ArrayQueue *q, int id);
int queue_find_by_id(const ArrayQueue *q, int id, Person *out);
int queue_update_by_id(ArrayQueue *q, int id, const char *newName, int newIsHeavy);
int queue_remove_by_id(ArrayQueue *q, int id, Person *removed);
void queue_display(const ArrayQueue *q);

#endif /* ARRAY_QUEUE_H */
