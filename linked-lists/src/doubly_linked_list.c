#include "doubly_linked_list.h"
#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>

typedef struct node_dll {
    int data;
    struct node_dll *prev;
    struct node_dll *next;
} node_dll;

/**
 * Allocates an unlinked node holding data.
 * Returns NULL if memory allocation fails.
 * Complexity: O(1).
 */
static node_dll *create_node(int data) {
    node_dll *node = malloc(sizeof(*node));
    if (node == NULL) {
        return NULL;
    }
    node->data = data;
    node->next = NULL;
    node->prev = NULL;
    return node;
}

doubly_linked_list *dll_create(void) {
    doubly_linked_list *list = malloc(sizeof(*list));
    if (list == NULL) {
        return NULL;
    }

    list->head = NULL;
    list->tail = NULL;
    return list;
}

void dll_destroy(doubly_linked_list *list) {
    if (list == NULL) {
        return;
    }
    node_dll *node = list->head;
    while (node != NULL) {
        node_dll *next = node->next;
        free(node);
        node = next;
    }
    free(list);
}

bool dll_prepend(doubly_linked_list *list, int data) {
    if (list == NULL) {
        return false;
    }
    node_dll *node = create_node(data);
    if (node == NULL) {
        return false;
    }
    if (list->head == NULL) {
        list->tail = node;
    } else {
        node->next = list->head;
        list->head->prev = node;
    }
    list->head = node;
    return true;
}

bool dll_append(doubly_linked_list *list, int data) {
    if (list == NULL) {
        return false;
    }
    node_dll *node = create_node(data);
    if (node == NULL) {
        return false;
    }
    if (list->tail == NULL) {
        list->head = node;
    } else {
        node->prev = list->tail;
        list->tail->next = node;
    }
    list->tail = node;
    return true;
}

void dll_print(doubly_linked_list *list) {
    if (list == NULL) {
        return;
    }
    node_dll *node = list->head;
    
    while(node != NULL) {
        printf("%d \n", node->data);
        node = node->next;
    }
}

bool dll_delete_node(doubly_linked_list *list, int data) {
    if (list == NULL) {
        return false;
    }
    node_dll *current = list->head;

    while (current != NULL && current->data != data) {
        current = current->next;
    }

    if (current == NULL) {
        return false;
    }

    if (current->prev == NULL) {
        list->head = current->next;
    } else {
        current->prev->next = current->next;
    }

    if (current->next == NULL) {
        list->tail = current->prev;
    } else {
        current->next->prev = current->prev;
    }

    free(current);
    return true;
}

bool dll_remove_head(doubly_linked_list *list, int *out) {
    if (list == NULL || out == NULL || list->head == NULL) {
        return false;
    }
    node_dll *old_head = list->head;
    *out = old_head->data;
    list->head = old_head->next;
    if (list->head != NULL) {
        list->head->prev = NULL;
    } else {
        list->tail = NULL;
    }
    free(old_head);
    return true;
}

bool dll_get_head(const doubly_linked_list *list, int *out) {
    if (list == NULL || out == NULL || list->head == NULL) {
        return false;
    }
    *out = list->head->data;
    return true;
}

bool dll_is_empty(const doubly_linked_list *list) {
    return list == NULL || list->head == NULL;
}