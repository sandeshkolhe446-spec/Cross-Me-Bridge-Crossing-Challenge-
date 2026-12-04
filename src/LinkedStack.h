#ifndef LINKED_STACK_H
#define LINKED_STACK_H

#include "Person.h"

typedef struct StackNode {
    Person data;
    struct StackNode *next;
} StackNode;

typedef struct {
    StackNode *topNode;
    int count;
} LinkedStack;

void stack_init(LinkedStack *s);
int stack_is_empty(const LinkedStack *s);
int stack_size(const LinkedStack *s);
void stack_clear(LinkedStack *s);
int stack_push(LinkedStack *s, Person p);
int stack_pop(LinkedStack *s, Person *out);
int stack_peek(const LinkedStack *s, Person *out);
int stack_contains_id(const LinkedStack *s, int id);
void stack_display(const LinkedStack *s);

#endif /* LINKED_STACK_H */
