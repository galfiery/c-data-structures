# Doubly Linked List

A **doubly linked list** is a chain of nodes linked in **both directions**. Each node holds a value, a pointer to the **next** node and a pointer to the **previous** one. The list remembers both ends: the **head** (first node) and the **tail** (last node).

Think of a train: from each car you can move forward or backward, and you can board from either end.

## How to read the diagrams

```
[10]     a node holding the value 10
<-->     two neighbours linked both ways ("next" and "prev")
NULL     no node on that side
^        the node that "head" or "tail" points to
```

## Structure

```
NULL <-- [10] <--> [20] <--> [30] --> NULL
          ^                   ^
         head                tail
```

- The first node's `prev` and the last node's `next` are `NULL`.
- If A's `next` is B, then B's `prev` must be A. Every operation keeps this rule.
- In an empty list, both `head` and `tail` are `NULL`.

To keep the next diagrams short, the `NULL` at the two ends is not drawn.

## Operations

### Prepend: add at the beginning (`dll_prepend`)

```
Before:  [10] <--> [20]
          ^         ^
         head      tail

After:   [5]  <--> [10] <--> [20]
          ^                   ^
         head                tail
         (new)
```

1. The new node's `next` points to the old head.
2. The old head's `prev` points to the new node.
3. `head` points to the new node.

**O(1)**.

### Append: add at the end (`dll_append`)

```
Before:  [10] <--> [20]
          ^         ^
         head      tail

After:   [10] <--> [20] <--> [30]
          ^                   ^
         head                tail
                             (new)
```

1. The new node's `prev` points to the old tail.
2. The old tail's `next` points to the new node.
3. `tail` points to the new node.

No walking needed, thanks to `tail`: **O(1)**.

### Adding to an empty list

The only node is both the first and the last:

```
Before:  (empty)    head = NULL, tail = NULL

After:   [10]
          ^
         head and tail
```

### Delete by value (`dll_delete_node`)

Example: delete 20.

```
Before:  [10] <--> [20] <--> [30]
          ^                   ^
         head                tail

After:   [10] <--> [30]
          ^         ^
         head      tail
```

1. Walk from the head until you find the value. If it is not there, return `false`.
2. Link its two neighbours to each other.
3. Free the node.

Finding the node is **O(n)**, but unlinking it is **O(1)**: the node already knows both neighbours.

When a neighbour is missing, `head` or `tail` moves instead:

| Deleted node | What changes |
|---|---|
| Middle | The two neighbours are linked together |
| Head | `head` moves to the next node |
| Tail | `tail` moves to the previous node |
| Only node | `head` and `tail` become `NULL` |

### Remove the head (`dll_remove_head`)

```
Before:  [10] <--> [20] <--> [30]
          ^                   ^
         head                tail

After:   [20] <--> [30]               out = 10
          ^         ^
         head      tail
```

Moves `head` forward, frees the old node and gives its value back through `out`. No search needed: **O(1)**.

### Destroy (`dll_destroy`)

Frees the nodes one by one, then the list. Each node's `next` must be saved **before** freeing the node.

## Complexity

| Operation | Time | Why |
|---|---|---|
| Prepend | O(1) | Only touches the head |
| Append | O(1) | Only touches the tail |
| Search / delete by value | O(n) | Walks from the head |
| Read / remove the head | O(1) | Only touches the head |
| Is empty | O(1) | Checks the head |
| Print / destroy | O(n) | Visits every node |

## Singly vs doubly

| | Singly | Doubly |
|---|---|---|
| Pointers per node | 1 (`next`) | 2 (`prev`, `next`) |
| Append | O(n) | O(1) |
| Unlink a known node | O(n) | O(1) |
| Walk backward | No | Yes |

In short: a doubly linked list uses **more memory** to be **faster and more flexible**.
