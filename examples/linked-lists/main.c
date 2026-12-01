#include "singly_linked_list.h"
#include <stdio.h>

int main(void) {
    singly_linked_list *list = init_list(32);
    printf("%d", get_head_data(list));
    destroy_list(list);
}