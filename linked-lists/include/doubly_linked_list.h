#ifndef DOUBLY_LINKED_LIST_H
#define DOUBLY_LINKED_LIST_H

#include <stdbool.h>

typedef struct node_dll node_dll;

typedef struct doubly_linked_list {
    struct node_dll *head;
    struct node_dll *tail;
} doubly_linked_list;

/**
 * Creates an empty list.
 * Returns NULL if memory allocation fails.
 * Complexity: O(1).
 */
doubly_linked_list *dll_create(void);

/**
 * Frees the list and all of its nodes.
 * Complexity: O(n).
 */
void dll_destroy(doubly_linked_list *list);

/**
 * Inserts a new node holding data at the beginning of the list.
 * Returns false if list is NULL or memory allocation fails.
 * Complexity: O(1).
 */
bool dll_prepend(doubly_linked_list *list, int data);

/**
 * Inserts a new node holding data at the end of the list.
 * Returns false if list is NULL or memory allocation fails.
 * Complexity: O(1).
 */
bool dll_append(doubly_linked_list *list, int data);

/**
 * Prints the value of each node, one per line, from head to tail.
 * Complexity: O(n).
 */
void dll_print(doubly_linked_list *list);

/**
 * Deletes the first node holding data.
 * Returns false if list is NULL or data is not found.
 * Complexity: O(n).
 */
bool dll_delete_node(doubly_linked_list *list, int data);

/**
 * Removes the first node of the list and stores its data in *out.
 * Returns true if a node was removed, false if list or out is NULL,
 * or the list is empty. On failure, *out is left unchanged.
 * Complexity: O(1).
 */
bool dll_remove_head(doubly_linked_list *list, int *out);

/**
 * Stores the data of the first node in *out without removing the node.
 * Returns true on success, false if list or out is NULL, or the list
 * is empty. On failure, *out is left unchanged.
 * Complexity: O(1).
 */
bool dll_get_head(const doubly_linked_list *list, int *out);

/**
 * Returns true if the list has no nodes or is NULL, false otherwise.
 * Complexity: O(1).
 */
bool dll_is_empty(const doubly_linked_list *list);

#endif