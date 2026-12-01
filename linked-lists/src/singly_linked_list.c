#include "singly_linked_list.h"
#include <stdlib.h>

typedef struct node_sll {
    int data;
    struct node_sll *next;
} node_sll;

singly_linked_list *init_list(int first_node_data) {
    node_sll *node = malloc(sizeof(*node));
    if (node == NULL) {
        return NULL;
    }

    singly_linked_list *list = malloc(sizeof(*list));
    if (list == NULL) {
        free(node);
        return NULL;
    }
    
    node->data = first_node_data;
    node->next = NULL;
    list->head = node;
    return list;
}

void destroy_list(singly_linked_list *list) {
    if (list == NULL) {
        return;
    }
    free(list->head);
    free(list);
}

int get_head_data(singly_linked_list *list) {
    if (list == NULL) {
        return -1;
    }

    if (list->head == NULL) {
        return -1;
    }

    return list->head->data;
}