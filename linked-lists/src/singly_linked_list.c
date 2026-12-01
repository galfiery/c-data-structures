#include "singly_linked_list.h"
#include <stdlib.h>

typedef struct node_sll {
    int data;
    struct node_sll *next;
} node_sll;

static node_sll *alloc_node(int data) {
    node_sll *node = malloc(sizeof(*node));
    if (node == NULL) {
        return NULL;
    }
    node->next = NULL;
    node->data = data;
    return node;
}

static singly_linked_list *alloc_list() {
    singly_linked_list *list = malloc(sizeof(*list));
    if (list == NULL) {
        return NULL;
    }
    
    list->head = NULL;
    return list;
}

singly_linked_list *init_list(int first_node_data) {
    node_sll *node = alloc_node(first_node_data);
    if (node == NULL) {
        return NULL;
    }

    singly_linked_list *list = alloc_list();

    if (list == NULL) {
        free(node);
        return NULL;
    }

    list->head = node;
    return list;
}

void destroy_list(singly_linked_list *list) {
    if (list == NULL) {
        return;
    }
    node_sll *b = list->head;
    while (b != NULL) {
        node_sll *next = b->next;
        free(b);
        b = next;
    }
    free(list);
}

void prepend_node(singly_linked_list *list, int data) {
    if (list == NULL) {
        return;
    }
    
    node_sll *nb = alloc_node(data);

    if (nb == NULL) {
        return;
    }

    nb->next = list->head;
    list->head = nb;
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