#ifndef SINGLY_LINKED_LIST_H
#define SINGLY_LINKED_LIST_H

typedef struct node_sll node_sll;

typedef struct singly_linked_list {
    node_sll *head;
} singly_linked_list;

singly_linked_list *init_list(int first_node_data);
void destroy_list(singly_linked_list *list);
void prepend_node(singly_linked_list *list, int data);
void append_node(singly_linked_list *list, int data);
void print_list(singly_linked_list *list);

#endif