# Doubly Linked List

A **doubly linked list** is a sequence of nodes where each node stores a value and two pointers: **prev** to the previous node and **next** to the next one. The list keeps pointers to both ends, the **head** and the **tail**.

Compared with a singly linked list, every node costs one extra pointer, but in return the list can be walked in both directions, both ends can be reached in O(1), and a node can be unlinked without searching for its predecessor.

> Implementation: [`linked-lists/include/doubly_linked_list.h`](../../../linked-lists/include/doubly_linked_list.h)

## Node layout

Each node holds `prev`, `data` and `next`. The list holds `head` and `tail`. The first node's `prev` and the last node's `next` are `NULL`.

```mermaid
flowchart LR
    H["list.head"] --> A
    T["list.tail"] --> C
    A["prev | 10 | next"] <--> B["prev | 20 | next"]
    B <--> C["prev | 30 | next"]
    A -. prev .-> N1
    C -. next .-> N2(["NULL"])
```

Every pair of neighbours is linked **both ways**: if `a.next == b` then `b.prev == a`. Every operation must keep this invariant.

## Insertion

### First node into an empty list

In an empty list both `head` and `tail` are `NULL`. The new node is at the same time the first and the last node, so **both** `head` and `tail` point to it, and its `prev` and `next` stay `NULL`.

```mermaid
flowchart LR
    subgraph Before
        H1["head"] --> N1(["NULL"])
        T1["tail"] --> N1
    end
    subgraph After
        H2["head"] --> X["prev | 10 | next"]
        T2["tail"] --> X
    end
```

### Prepend (`dll_prepend`)

1. New node's `next` = current head.
2. Current head's `prev` = new node.
3. `head` = new node.

`tail` does not change (unless the list was empty, see above). **O(1)**.

```mermaid
flowchart LR
    H["head"] -. "3. head = new" .-> X["prev | 5 (new) | next"]
    X -- "1. new.next = old head" --> A["prev | 10 | next"]
    A -- "2. old head.prev = new" --> X
    A <--> B["prev | 20 | next"]
    T["tail"] --> B
```

### Append (`dll_append`)

The mirror image of prepend, working on the `tail` side:

1. New node's `prev` = current tail.
2. Current tail's `next` = new node.
3. `tail` = new node.

Thanks to the `tail` pointer no traversal is needed: **O(1)**.

```mermaid
flowchart LR
    H["head"] --> A["prev | 10 | next"]
    A <--> B["prev | 20 | next"]
    B -- "2. old tail.next = new" --> X["prev | 30 (new) | next"]
    X -- "1. new.prev = old tail" --> B
    T["tail"] -. "3. tail = new" .-> X
```

## Deletion by value (`dll_delete_node`)

1. Walk from the head until `current` holds the value. If you reach `NULL`, return `false`.
2. Unlink `current` by fixing its **left side** and its **right side** independently.
3. Free `current` and return `true`.

Finding the node is O(n), but the unlink is **O(1)**: thanks to `prev`, the node already knows both neighbours, so no extra pointer has to be kept while walking.

The two sides are handled separately:

| Side | If a neighbour exists | If there is no neighbour |
|---|---|---|
| **Left** | `current.prev.next = current.next` | `current` is the head: `head = current.next` |
| **Right** | `current.next.prev = current.prev` | `current` is the tail: `tail = current.prev` |

### Middle node

Both neighbours exist, so they are linked directly to each other:

```mermaid
flowchart LR
    H["head"] --> A["prev | 10 | next"]
    A -. "prev.next = current.next" .-> C["prev | 30 | next"]
    C -. "next.prev = current.prev" .-> A
    A --- B["prev | 20 | next<br/>(current, to delete)"]
    B --- C
    T["tail"] --> C
    style B stroke-dasharray: 5 5
```

### Head or tail

- **Deleting the head**: there is no left neighbour, so `head` moves to the next node, and that node's `prev` becomes `NULL`.
- **Deleting the tail**: there is no right neighbour, so `tail` moves to the previous node, and that node's `next` becomes `NULL`.

```mermaid
flowchart LR
    subgraph "Delete head (10)"
        H1["head"] -. "head = current.next" .-> B1["prev | 20 | next"]
        A1["prev | 10 | next<br/>(deleted)"] --- B1
        B1 -. "prev = NULL" .-> N1(["NULL"])
    end
    subgraph "Delete tail (30)"
        T2["tail"] -. "tail = current.prev" .-> B2["prev | 20 | next"]
        B2 --- C2["prev | 30 | next<br/>(deleted)"]
        B2 -. "next = NULL" .-> N2(["NULL"])
    end
    style A1 stroke-dasharray: 5 5
    style C2 stroke-dasharray: 5 5
```

### Only node

When the node is both head and tail, both "no neighbour" branches apply: `head = current.next` gives `NULL`, and `tail = current.prev` gives `NULL`. The list is correctly left **empty**, with no special case needed.

```mermaid
flowchart LR
    subgraph Before
        H1["head"] --> X["prev | 10 | next"]
        T1["tail"] --> X
    end
    subgraph After
        H2["head"] --> N(["NULL"])
        T2["tail"] --> N
    end
```

## Destroy (`dll_destroy`)

Walk from the head, saving `next` **before** freeing each node (a freed node must not be read), then free the list itself. **O(n)**.

## Complexity

| Operation | Time | Notes |
|---|---|---|
| Access / search by value | O(n) | Walk from head (or from tail) |
| Prepend | O(1) | Uses `head` |
| Append | O(1) | Uses `tail` |
| Delete by value | O(n) | O(n) search + O(1) unlink |
| Delete given a node pointer | O(1) | Both neighbours are known through `prev` and `next` |
| Delete first / last node | O(1) | Through `head` / `tail` |
| Destroy | O(n) | Every node is freed |
| Extra memory per node | 2 pointers | `prev` and `next` |

## Singly vs doubly

| | Singly | Doubly |
|---|---|---|
| Pointers per node | 1 (`next`) | 2 (`prev`, `next`) |
| List pointers | `head` | `head`, `tail` |
| Append | O(n) | O(1) |
| Unlink a known node | O(n) (needs predecessor) | O(1) |
| Backward traversal | Not possible | Yes, from `tail` via `prev` |
