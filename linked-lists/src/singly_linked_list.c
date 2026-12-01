#include "singly_linked_list.h"
#include <stdlib.h>
#include <stdio.h>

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
    singly_linked_list *list = alloc_list();

    if (list == NULL) {
        return NULL;
    }

    append_node(list, first_node_data);

    if (list->head == NULL) {
        free(list);
        return NULL;
    }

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

void append_node(singly_linked_list *list, int data) {
    if (list == NULL) {
        return;
    }

    node_sll *nb = alloc_node(data);

    if (nb == NULL) {
        return;
    }

    node_sll *node = list->head;

    if (node == NULL) {
        list->head = nb;
        return;
    }

    while(node->next != NULL) {
        node = node->next;
    }

    node->next = nb;
}

void print_list(singly_linked_list *list) {
    if (list == NULL) {
        return;
    }

    node_sll *head = list->head;
    if (head == NULL) {
        return;
    }

    while (head != NULL) {
        printf("%d \n", head->data);
        head = head->next;
    }
}