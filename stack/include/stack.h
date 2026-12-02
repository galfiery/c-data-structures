#ifndef STACK_H
#define STACK_H

#include <stdbool.h>
#include <stddef.h>

typedef struct stack stack;

/**
 * Creates an empty stack.
 * Returns NULL if memory allocation fails.
 * Complexity: O(1).
 */
stack *stack_create(void);

/**
 * Frees the stack and all of its elements.
 * Does nothing if s is NULL.
 * Complexity: O(n).
 */
void stack_destroy(stack *s);

/**
 * Pushes data onto the top of the stack.
 * Returns true on success, false if s is NULL or memory allocation fails.
 * Complexity: O(1).
 */
bool stack_push(stack *s, int data);

/**
 * Removes the top element of the stack and stores its data in *out.
 * Returns true if an element was removed, false if s or out is NULL,
 * or the stack is empty. On failure, *out is left unchanged.
 * Complexity: O(1).
 */
bool stack_pop(stack *s, int *out);

/**
 * Stores the data of the top element in *out without removing it.
 * Returns true on success, false if s or out is NULL, or the stack
 * is empty. On failure, *out is left unchanged.
 * Complexity: O(1).
 */
bool stack_peek(const stack *s, int *out);

/**
 * Returns true if the stack has no elements or is NULL, false otherwise.
 * Complexity: O(1).
 */
bool stack_is_empty(const stack *s);

/**
 * Returns the number of elements in the stack, or 0 if s is NULL.
 * Complexity: O(1).
 */
size_t stack_size(const stack *s);

/**
 * Prints the elements of the stack to stdout, one per line,
 * from the top to the bottom (the order in which they would be popped).
 * Intended for debugging: it is not a standard stack operation.
 * Does nothing if s is NULL or the stack is empty.
 * Complexity: O(n).
 */
void stack_print(const stack *s);

#endif
