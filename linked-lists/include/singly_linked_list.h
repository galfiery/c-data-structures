#ifndef SINGLY_LINKED_LIST_H
#define SINGLY_LINKED_LIST_H

typedef struct node_sll node_sll;

typedef struct singly_linked_list {
    node_sll *head;
} singly_linked_list;

/**
 * Creates a list containing a single node that holds first_node_data.
 * Returns NULL if memory allocation fails.
 * The caller must release the list with sll_destroy.
 */
singly_linked_list *sll_create(int first_node_data);

/**
 * Frees the list and all of its nodes.
 * The list pointer must not be used after this call.
 * Does nothing if list is NULL.
 */
void sll_destroy(singly_linked_list *list);

/**
 * Inserts a new node holding data at the beginning of the list. O(1).
 * Does nothing if list is NULL; if memory allocation fails,
 * the list is left unchanged.
 */
void sll_prepend(singly_linked_list *list, int data);

/**
 * Inserts a new node holding data at the end of the list. O(n).
 * Does nothing if list is NULL; if memory allocation fails,
 * the list is left unchanged.
 */
void sll_append(singly_linked_list *list, int data);

/**
 * Prints the value of each node to standard output, one per line,
 * from head to tail.
 * Prints nothing if list is NULL or empty.
 */
void sll_print(singly_linked_list *list);

#endif