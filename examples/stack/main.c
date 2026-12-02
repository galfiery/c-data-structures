#include "stack.h"
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    stack *s = stack_create();
    if (s == NULL) {
        return 1;
    }

    int out = 0;
    stack_push(s, 32);
    stack_push(s, 83);
    stack_push(s, 78);
    stack_push(s, 24);

    printf("\n ---- Stack (LIFO) ------ \n");

    stack_print(s);

    if (stack_pop(s, &out)) {
        printf("pop: %d\n", out);
    }
    
    printf("\n ---- Stack after pop (24 was last in, first out) ------ \n");

    stack_print(s);

    stack_destroy(s);

    return 0;
}