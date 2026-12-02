#include "singly_linked_list.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

typedef struct node_sll {
    int data;
    struct node_sll *next;
} node_sll;

/**
 * Allocates an unlinked node holding data.
 * Returns NULL if memory allocation fails.
 * Complexity: O(1).
 */
static node_sll *create_node(int data) {
    node_sll *node = malloc(sizeof(*node));
    if (node == NULL) {
        return NULL;
    }
    node->next = NULL;
    node->data = data;
    return node;
}

/**
 * Allocates a list with no nodes.
 * Returns NULL if memory allocation fails.
 * Complexity: O(1).
 */
static singly_linked_list *create_empty_list() {
    singly_linked_list *list = malloc(sizeof(*list));
    if (list == NULL) {
        return NULL;
    }
    
    list->head = NULL;
    return list;
}

singly_linked_list *sll_create(int first_node_data) {
    singly_linked_list *list = create_empty_list();

    if (list == NULL) {
        return NULL;
    }

    sll_append(list, first_node_data);

    if (list->head == NULL) {
        free(list);
        return NULL;
    }

    return list;
}

void sll_destroy(singly_linked_list *list) {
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

bool sll_prepend(singly_linked_list *list, int data) {
    if (list == NULL) {
        return false;
    }
    
    node_sll *nb = create_node(data);

    if (nb == NULL) {
        return false;
    }

    nb->next = list->head;
    list->head = nb;
    return true;
}

bool sll_append(singly_linked_list *list, int data) {
    if (list == NULL) {
        return false;
    }

    node_sll *nb = create_node(data);

    if (nb == NULL) {
        return false;
    }

    node_sll *node = list->head;

    if (node == NULL) {
        list->head = nb;
        return true;
    }

    while(node->next != NULL) {
        node = node->next;
    }

    node->next = nb;
    return true;
}

void sll_print(singly_linked_list *list) {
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

bool sll_delete_node(singly_linked_list *list, int data) {
    if (list == NULL) {
        return false;
    }
    node_sll *current = list->head;
    if (current == NULL) {
        return false;
    }
    if (current->data == data) {
        list->head = current->next;
        free(current);
        return true;
    }
    node_sll *prev = NULL;
    while (current != NULL && current->data != data) {
        prev = current;
        current = current->next;
    }
    if (current == NULL) {
        return false;
    }

    prev->next = current->next;
    free(current);
    return true;
}