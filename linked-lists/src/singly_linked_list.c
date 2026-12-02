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
singly_linked_list *sll_create(void) {
    singly_linked_list *list = malloc(sizeof(*list));
    if (list == NULL) {
        return NULL;
    }
    
    list->head = NULL;
    return list;
}

void sll_destroy(singly_linked_list *list) {
    if (list == NULL) {
        return;
    }
    node_sll *current = list->head;
    while (current) {
        node_sll *next = current->next;
        free(current);
        current = next;
    }
    free(list);
}

bool sll_prepend(singly_linked_list *list, int data) {
    if (list == NULL) {
        return false;
    }
    
    node_sll *new_node = create_node(data);

    if (new_node == NULL) {
        return false;
    }

    new_node->next = list->head;
    list->head = new_node;
    return true;
}

bool sll_append(singly_linked_list *list, int data) {
    if (list == NULL) {
        return false;
    }

    node_sll *new_node = create_node(data);

    if (new_node == NULL) {
        return false;
    }

    node_sll *node = list->head;

    if (node == NULL) {
        list->head = new_node;
        return true;
    }

    while(node->next != NULL) {
        node = node->next;
    }

    node->next = new_node;
    return true;
}

void sll_print(const singly_linked_list *list) {
    if (list == NULL) {
        return;
    }

    node_sll *current = list->head;

    while (current != NULL) {
        printf("%d \n", current->data);
        current = current->next;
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

bool sll_remove_head(singly_linked_list *list, int *out) {
    if (list == NULL || list->head == NULL || out == NULL) {
        return false;
    }
    node_sll *old_head = list->head;
    *out = old_head->data;
    list->head = old_head->next;
    free(old_head);
    return true;
}

bool sll_is_empty(const singly_linked_list *list) {
    if (list == NULL || list->head == NULL) {
        return true;
    }
    return false;
}

bool sll_get_head(const singly_linked_list *list, int *out) {
    if (list == NULL || out == NULL || list->head == NULL) {
        return false;
    }
    *out = list->head->data;
    return true;
}