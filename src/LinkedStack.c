#include "LinkedStack.h"
#include <stdio.h>
#include <stdlib.h>

void stack_init(LinkedStack *s) {
    s->topNode = NULL;
    s->count = 0;
}

int stack_is_empty(const LinkedStack *s) {
    return s->topNode == NULL;
}

int stack_size(const LinkedStack *s) {
    return s->count;
}

void stack_clear(LinkedStack *s) {
    while (s->topNode != NULL) {
        StackNode *temp = s->topNode;
        s->topNode = s->topNode->next;
        free(temp);
    }
    s->count = 0;
}

int stack_push(LinkedStack *s, Person p) {
    StackNode *node = (StackNode *)malloc(sizeof(StackNode));
    if (node == NULL) {
        return 0;
    }
    node->data = p;
    node->next = s->topNode;
    s->topNode = node;
    s->count++;
    return 1;
}

int stack_pop(LinkedStack *s, Person *out) {
    if (stack_is_empty(s)) {
        return 0;
    }
    StackNode *temp = s->topNode;
    if (out != NULL) {
        *out = temp->data;
    }
    s->topNode = temp->next;
    free(temp);
    s->count--;
    return 1;
}

int stack_peek(const LinkedStack *s, Person *out) {
    if (stack_is_empty(s)) {
        return 0;
    }
    if (out != NULL) {
        *out = s->topNode->data;
    }
    return 1;
}

int stack_contains_id(const LinkedStack *s, int id) {
    const StackNode *curr = s->topNode;
    while (curr != NULL) {
        if (curr->data.id == id) {
            return 1;
        }
        curr = curr->next;
    }
    return 0;
}

void stack_display(const LinkedStack *s) {
    if (stack_is_empty(s)) {
        printf("  [EMPTY - heavy waits here]\n");
        return;
    }
    printf("  TOP -> ");
    const StackNode *curr = s->topNode;
    while (curr != NULL) {
        printf("[P%d: %s%s]", curr->data.id, curr->data.name,
               curr->data.isHeavy ? " *HEAVY*" : "");
        if (curr->next != NULL) {
            printf(" -> ");
        }
        curr = curr->next;
    }
    printf(" -> BOTTOM\n");
}
