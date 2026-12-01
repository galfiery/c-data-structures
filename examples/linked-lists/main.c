#include "singly_linked_list.h"
#include <stdio.h>

int main(void) {
    singly_linked_list *list = init_list(32);
    append_node(list, 8);
    append_node(list, 12);
    prepend_node(list, 21);
    prepend_node(list, 56);
    print_list(list);
    destroy_list(list);
}