#include "queue.h"
#include <stdio.h>

int main(void) {
    queue *q = queue_create();
    if (q == NULL) {
        return 1;
    }

    int out = 0;
    queue_enqueue(q, 32);
    queue_enqueue(q, 83);
    queue_enqueue(q, 78);
    queue_enqueue(q, 24);

    printf("\n ---- Queue (FIFO) ------ \n");

    queue_print(q);

    if (queue_dequeue(q, &out)) {
        printf("dequeue: %d\n", out);
    }

    printf("\n ---- Queue after dequeue (32 was first in, first out) ------ \n");

    queue_print(q);

    queue_destroy(q);

    return 0;
}
