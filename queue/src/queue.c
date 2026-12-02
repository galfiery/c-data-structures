#include "queue.h"
#include "doubly_linked_list.h"
#include <stddef.h>
#include <stdlib.h>

typedef struct queue {
    doubly_linked_list *list;
    size_t size;
} queue;

queue *queue_create(void) {
    queue *new_queue = malloc(sizeof(*new_queue));
    if (new_queue == NULL) {
        return NULL;
    }
    doubly_linked_list *list = dll_create();
    if (list == NULL) {
        free(new_queue);
        return NULL;
    }
    new_queue->size = 0;
    new_queue->list = list;
    return new_queue;
}

void queue_destroy(queue *q) {
    if (q == NULL) {
        return;
    }
    dll_destroy(q->list);
    free(q);
}

bool queue_enqueue(queue *q, int data) {
    if (q == NULL) {
        return false;
    }
    const bool result = dll_append(q->list, data);
    if (result) {
        q->size++;
    }
    return result;
}

bool queue_dequeue(queue *q, int *out) {
    if (q == NULL) {
        return false;
    }
    const bool result = dll_remove_head(q->list, out);
    if (result) {
        q->size--;
    }
    return result;
}

bool queue_peek(const queue *q, int *out) {
    if (q == NULL) {
        return false;
    }
    return dll_get_head(q->list, out);
}

bool queue_is_empty(const queue *q) {
    return (q == NULL || dll_is_empty(q->list));
}

size_t queue_size(const queue *q) {
    if (q == NULL) {
        return 0;
    }
    return q->size;
}

void queue_print(const queue *q) {
    if (q == NULL) {
        return;
    }
    dll_print(q->list);
}