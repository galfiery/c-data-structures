#ifndef QUEUE_H
#define QUEUE_H

#include <stdbool.h>
#include <stddef.h>

typedef struct queue queue;

/**
 * Creates an empty queue.
 * Returns NULL if memory allocation fails.
 * Complexity: O(1).
 */
queue *queue_create(void);

/**
 * Frees the queue and all of its elements.
 * Does nothing if q is NULL.
 * Complexity: O(n).
 */
void queue_destroy(queue *q);

/**
 * Adds data to the back of the queue.
 * Returns true on success, false if q is NULL or memory allocation fails.
 * Complexity: O(1).
 */
bool queue_enqueue(queue *q, int data);

/**
 * Removes the front element of the queue and stores its data in *out.
 * Returns true if an element was removed, false if q or out is NULL,
 * or the queue is empty. On failure, *out is left unchanged.
 * Complexity: O(1).
 */
bool queue_dequeue(queue *q, int *out);

/**
 * Stores the data of the front element in *out without removing it.
 * Returns true on success, false if q or out is NULL, or the queue
 * is empty. On failure, *out is left unchanged.
 * Complexity: O(1).
 */
bool queue_peek(const queue *q, int *out);

/**
 * Returns true if the queue has no elements or is NULL, false otherwise.
 * Complexity: O(1).
 */
bool queue_is_empty(const queue *q);

/**
 * Returns the number of elements in the queue, or 0 if q is NULL.
 * Complexity: O(1).
 */
size_t queue_size(const queue *q);

/**
 * Prints the elements of the queue to stdout, one per line,
 * from the front to the back (the order in which they would be dequeued).
 * Intended for debugging: it is not a standard queue operation.
 * Does nothing if q is NULL or the queue is empty.
 * Complexity: O(n).
 */
void queue_print(const queue *q);

#endif
