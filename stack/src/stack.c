#include "stack.h"
#include "linked-lists/include/singly_linked_list.h"
#include <stddef.h>
#include <stdlib.h>

typedef struct stack {
    singly_linked_list *list;
    size_t size;
} stack;

stack *stack_create(void) {
    stack *new_stack = malloc(sizeof(*new_stack));
    if (new_stack == NULL) {
        return NULL;
    }
    singly_linked_list *list = sll_create();
    if (list == NULL) {
        free(new_stack);
        return NULL;
    }
    new_stack->size = 0;
    new_stack->list = list;
    return new_stack;
}

void stack_destroy(stack *s) {
    if (s == NULL) {
        return;
    }
    sll_destroy(s->list);
    free(s);
}

bool stack_push(stack *s, int data) {
    if (s == NULL) {
        return false;
    }
    const bool result = sll_prepend(s->list, data);
    if (result) {
        s->size++;
    }
    return result;
}

bool stack_pop(stack *s, int *out) {
    if (s == NULL) {
        return false;
    }
    const bool result = sll_remove_head(s->list, out);
    if (result) {
        s->size--;
    }
    return result;
}

bool stack_peek(const stack *s, int *out) {
    if (s == NULL) {
        return false;
    }
    return sll_get_head(s->list, out);
}

bool stack_is_empty(const stack *s) {
    return (s == NULL || sll_is_empty(s->list));
}

size_t stack_size(const stack *s) {
    if (s == NULL) {
        return 0;
    }
    return s->size;
}

void stack_print(const stack *s) {
    if (s == NULL) {
        return;
    }
    sll_print(s->list);
}