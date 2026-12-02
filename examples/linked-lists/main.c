#include "singly_linked_list.h"
#include <stdio.h>

int main(void) {
    singly_linked_list *list = sll_create(32);
    sll_append(list, 8);
    sll_append(list, 12);
    sll_prepend(list, 21);
    sll_prepend(list, 56);
    sll_print(list);
    sll_destroy(list);
}