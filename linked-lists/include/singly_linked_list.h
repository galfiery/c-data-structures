#ifndef SINGLY_LINKED_LIST_H
#define SINGLY_LINKED_LIST_H

#include <stdbool.h>

typedef struct node_sll node_sll;

typedef struct singly_linked_list {
    node_sll *head;
} singly_linked_list;

/**
 * Creates an empty list.
 * Returns NULL if memory allocation fails.
 * Complexity: O(1).
 */
singly_linked_list *sll_create(void);

/**
 * Frees the list and all of its nodes.
 * Complexity: O(n).
 */
void sll_destroy(singly_linked_list *list);

/**
 * Inserts a new node holding data at the beginning of the list.
 * Returns true on success, false if list is NULL or memory allocation fails.
 * Complexity: O(1).
 */
bool sll_prepend(singly_linked_list *list, int data);

/**
 * Inserts a new node holding data at the end of the list.
 * Returns true on success, false if list is NULL or memory allocation fails.
 * Complexity: O(n).
 */
bool sll_append(singly_linked_list *list, int data);

/**
 * Prints the value of each node, one per line, from head to tail.
 * Complexity: O(n).
 */
void sll_print(const singly_linked_list *list);

/**
 * Removes the first node whose data equals the given value.
 * Returns true if a node was removed, false if the list is NULL,
 * empty, or does not contain the value.
 * Complexity: O(n).
 */
bool sll_delete_node(singly_linked_list *list, int data);

/**
 * Removes the first node of the list and stores its data in *out.
 * Returns true if a node was removed, false if list or out is NULL,
 * or the list is empty. On failure, *out is left unchanged.
 * Complexity: O(1).
 */
bool sll_remove_head(singly_linked_list *list, int *out);

/**
 * Returns true if the list has no nodes or is NULL, false otherwise.
 * Complexity: O(1).
 */
bool sll_is_empty(const singly_linked_list *list);

/**
 * Stores the data of the first node in *out without removing the node.
 * Returns true on success, false if list or out is NULL, or the list
 * is empty. On failure, *out is left unchanged.
 * Complexity: O(1).
 */
bool sll_get_head(const singly_linked_list *list, int *out);

#endif