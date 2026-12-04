#include "ArrayQueue.h"
#include <stdio.h>
#include <string.h>

void queue_init(ArrayQueue *q) {
    q->frontIdx = 0;
    q->rearIdx = -1;
    q->count = 0;
}

int queue_is_empty(const ArrayQueue *q) {
    return q->count == 0;
}

int queue_is_full(const ArrayQueue *q) {
    return q->count == QUEUE_MAX_CAPACITY;
}

int queue_size(const ArrayQueue *q) {
    return q->count;
}

void queue_clear(ArrayQueue *q) {
    queue_init(q);
}

int queue_enqueue(ArrayQueue *q, Person p) {
    if (queue_is_full(q)) {
        return 0;
    }
    q->rearIdx = (q->rearIdx + 1) % QUEUE_MAX_CAPACITY;
    q->data[q->rearIdx] = p;
    q->count++;
    return 1;
}

int queue_dequeue(ArrayQueue *q, Person *out) {
    if (queue_is_empty(q)) {
        return 0;
    }
    if (out != NULL) {
        *out = q->data[q->frontIdx];
    }
    q->frontIdx = (q->frontIdx + 1) % QUEUE_MAX_CAPACITY;
    q->count--;
    if (q->count == 0) {
        q->frontIdx = 0;
        q->rearIdx = -1;
    }
    return 1;
}

int queue_peek(const ArrayQueue *q, Person *out) {
    if (queue_is_empty(q)) {
        return 0;
    }
    if (out != NULL) {
        *out = q->data[q->frontIdx];
    }
    return 1;
}

int queue_contains_id(const ArrayQueue *q, int id) {
    for (int i = 0; i < q->count; ++i) {
        int idx = (q->frontIdx + i) % QUEUE_MAX_CAPACITY;
        if (q->data[idx].id == id) {
            return 1;
        }
    }
    return 0;
}

int queue_find_by_id(const ArrayQueue *q, int id, Person *out) {
    for (int i = 0; i < q->count; ++i) {
        int idx = (q->frontIdx + i) % QUEUE_MAX_CAPACITY;
        if (q->data[idx].id == id) {
            if (out != NULL) {
                *out = q->data[idx];
            }
            return 1;
        }
    }
    return 0;
}

int queue_update_by_id(ArrayQueue *q, int id, const char *newName, int newIsHeavy) {
    for (int i = 0; i < q->count; ++i) {
        int idx = (q->frontIdx + i) % QUEUE_MAX_CAPACITY;
        if (q->data[idx].id == id) {
            strncpy(q->data[idx].name, newName, MAX_NAME_LEN - 1);
            q->data[idx].name[MAX_NAME_LEN - 1] = '\0';
            q->data[idx].isHeavy = newIsHeavy ? 1 : 0;
            return 1;
        }
    }
    return 0;
}

int queue_remove_by_id(ArrayQueue *q, int id, Person *removed) {
    int foundPos = -1;
    for (int i = 0; i < q->count; ++i) {
        int idx = (q->frontIdx + i) % QUEUE_MAX_CAPACITY;
        if (q->data[idx].id == id) {
            foundPos = i;
            if (removed != NULL) {
                *removed = q->data[idx];
            }
            break;
        }
    }
    if (foundPos == -1) {
        return 0;
    }

    for (int i = foundPos; i < q->count - 1; ++i) {
        int curr = (q->frontIdx + i) % QUEUE_MAX_CAPACITY;
        int next = (q->frontIdx + i + 1) % QUEUE_MAX_CAPACITY;
        q->data[curr] = q->data[next];
    }
    q->rearIdx = (q->rearIdx - 1 + QUEUE_MAX_CAPACITY) % QUEUE_MAX_CAPACITY;
    q->count--;
    if (q->count == 0) {
        q->frontIdx = 0;
        q->rearIdx = -1;
    }
    return 1;
}

void queue_display(const ArrayQueue *q) {
    if (queue_is_empty(q)) {
        printf("  [EMPTY]\n");
        return;
    }
    printf("  FRONT -> ");
    for (int i = 0; i < q->count; ++i) {
        int idx = (q->frontIdx + i) % QUEUE_MAX_CAPACITY;
        const Person *p = &q->data[idx];
        printf("[P%d: %s%s]", p->id, p->name, p->isHeavy ? " *HEAVY*" : "");
        if (i < q->count - 1) {
            printf(" -> ");
        }
    }
    printf(" <- REAR\n");
}
