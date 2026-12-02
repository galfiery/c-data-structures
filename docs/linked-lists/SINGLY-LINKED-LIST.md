# Singly Linked List

A **singly linked list** is a chain of nodes. Each node holds a value and a pointer to the **next** node. The list only remembers the first node, called the **head**.

Think of a treasure hunt: each clue tells you where the next one is, and you can only start from the first.

## How to read the diagrams

```
[10]     a node holding the value 10
-->      a pointer
NULL     the end of the list
```

## Structure

```
head --> [10] --> [20] --> [30] --> NULL
```

- Links go **one way only**: from a node you can reach the next one, never the previous one.
- To reach a node you must always walk from the head.
- In an empty list, `head` is `NULL`:

```
head --> NULL
```

## Operations

### Prepend: add at the beginning (`sll_prepend`)

```
Before:  head --> [10] --> [20] --> NULL

After:   head --> [5] --> [10] --> [20] --> NULL
                  new
```

1. The new node points to the old head.
2. `head` points to the new node.

No walking needed: **O(1)**. It works on an empty list too.

### Append: add at the end (`sll_append`)

```
Before:  head --> [10] --> [20] --> NULL

After:   head --> [10] --> [20] --> [30] --> NULL
                                    new
```

1. Walk from the head to the last node.
2. The last node points to the new node.

The walk makes it **O(n)**. If the list is empty, the new node becomes the head.

### Delete by value (`sll_delete_node`)

Example: delete 20.

```
Before:  head --> [10] --> [20] --> [30] --> NULL
                  prev    current

After:   head --> [10] --> [30] --> NULL
```

1. Walk until `current` holds the value, remembering the node before it in `prev`.
2. Make `prev` skip the node: `prev->next = current->next`.
3. Free `current`.

**O(n)**, because the node must be found first. If the value is not there, it returns `false`.

Deleting the **head** is a special case, because there is no node before it. Just move `head` forward. Example: delete 10.

```
Before:  head --> [10] --> [20] --> NULL

After:   head --> [20] --> NULL
```

### Remove the head (`sll_remove_head`)

Moves `head` to the next node, frees the old one and gives its value back through `out`. No search needed: **O(1)**.

### Destroy (`sll_destroy`)

Frees the nodes one by one, then the list. Each node's `next` must be saved **before** freeing the node.

## Complexity

| Operation | Time | Why |
|---|---|---|
| Prepend | O(1) | Only touches the head |
| Append | O(n) | Walks to the last node |
| Search / delete by value | O(n) | Walks from the head |
| Read / remove the head | O(1) | Only touches the head |
| Is empty | O(1) | Checks the head |
| Print / destroy | O(n) | Visits every node |
