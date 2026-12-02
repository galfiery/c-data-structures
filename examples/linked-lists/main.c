#include "singly_linked_list.h"
#include "doubly_linked_list.h"
#include <stdio.h>

int main(void) {
    singly_linked_list *singly_list = sll_create();
    doubly_linked_list *doubly_list = dll_create();

    printf("--- Signly linked list --- \n");

    sll_append(singly_list, 8);
    sll_append(singly_list, 12);
    sll_prepend(singly_list, 21);
    sll_prepend(singly_list, 56);
    sll_print(singly_list);
    sll_delete_node(singly_list, 21);

    printf("--- Signly linked list without 21 --- \n");

    sll_print(singly_list);
    sll_destroy(singly_list);

    printf("--- Doubly linked list --- \n");

    dll_append(doubly_list, 78);
    dll_append(doubly_list, 28);
    dll_prepend(doubly_list, 87);
    dll_prepend(doubly_list, 34);
    dll_print(doubly_list);

    printf("--- Doubly linked list without 87 --- \n");

    dll_delete_node(doubly_list, 87);
    dll_print(doubly_list);
    dll_destroy(doubly_list);
}