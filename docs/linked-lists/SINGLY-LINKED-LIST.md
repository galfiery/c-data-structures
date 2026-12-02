# Singly Linked List

A **singly linked list** is a sequence of nodes where each node stores a value and a pointer to the **next** node. The list itself only keeps a pointer to the first node, the **head**. The last node points to `NULL`.

Nodes are allocated one by one on the heap, so the list grows and shrinks freely, but there is no random access: to reach the *i*-th element you have to walk from the head.

> Implementation: [`linked-lists/include/singly_linked_list.h`](../../../linked-lists/include/singly_linked_list.h)

## Node layout

Each node holds `data` and `next`. The list holds only `head`.

```mermaid
flowchart LR
    L["list<br/>head"] --> A
    A["data: 10<br/>next"] --> B["data: 20<br/>next"]
    B --> C["data: 30<br/>next"]
    C --> N(["NULL"])
```

Links go in **one direction only**: from a node you can reach its successor, never its predecessor.

## Insertion

### First node into an empty list

When the list is empty, `head` is `NULL`. The new node becomes the head and its `next` stays `NULL`.

```mermaid
flowchart LR
    subgraph Before
        L1["list<br/>head"] --> N1(["NULL"])
    end
    subgraph After
        L2["list<br/>head"] --> X["data: 10<br/>next"] --> N2(["NULL"])
    end
```

### Prepend (insert at the head)

1. The new node's `next` points to the current head.
2. `head` points to the new node.

Only two pointers change, no traversal is needed: **O(1)**. The same two steps also work on an empty list, because the new node's `next` just becomes `NULL`.

```mermaid
flowchart LR
    L["list<br/>head"] -. "2. head = new" .-> X["data: 5 (new)<br/>next"]
    X -- "1. new.next = old head" --> A["data: 10<br/>next"]
    A --> B["data: 20<br/>next"] --> N(["NULL"])
```

### Append (insert at the tail)

The list has no `tail` pointer, so you must **walk from the head to the last node** (the one whose `next` is `NULL`), then link the new node after it. The walk makes append **O(n)**.

```mermaid
flowchart LR
    L["list<br/>head"] --> A["data: 10<br/>next"]
    A --> B["data: 20<br/>next<br/>(last node, found by walking)"]
    B -. "last.next = new" .-> X["data: 30 (new)<br/>next"]
    X --> N(["NULL"])
```

If the list is empty there is no last node: the new node simply becomes the head.

## Deletion by value

To remove a node you must make its **predecessor** skip over it. Since nodes do not know their predecessor, you keep a `prev` pointer while traversing.

1. Walk the list with `current`, remembering the previous node in `prev`.
2. Stop when `current` holds the value (or reaches `NULL`: value not found).
3. Unlink: `prev.next = current.next`.
4. Free `current`.

```mermaid
flowchart LR
    L["list<br/>head"] --> A["data: 10<br/>(prev)"]
    A -. "prev.next = current.next" .-> C["data: 30<br/>next"]
    A -- "old link" --> B["data: 20<br/>(current, to delete)"]
    B --> C
    C --> N(["NULL"])
    style B stroke-dasharray: 5 5
```

**Special case: deleting the head.** The head has no predecessor, so instead of updating `prev.next` you update `head` itself: `head = head.next`. If it was the only node, `head` becomes `NULL` and the list is empty.

```mermaid
flowchart LR
    L["list<br/>head"] -. "head = head.next" .-> B["data: 20<br/>next"]
    L -- "old link" --> A["data: 10<br/>(to delete)"]
    A --> B
    B --> N(["NULL"])
    style A stroke-dasharray: 5 5
```

**Why deletion is O(n).** The unlink itself is O(1), just one pointer change. The cost is in *finding* the node and, above all, its predecessor. Even if you already had a pointer to the node to delete, you would still need to walk from the head to find the node before it. A doubly linked list removes this limitation.

## Complexity

| Operation | Time | Notes |
|---|---|---|
| Access / search by value | O(n) | Must walk from the head |
| Prepend | O(1) | Only `head` and the new node change |
| Append | O(n) | Must walk to the last node (no `tail` pointer) |
| Delete by value | O(n) | Search with `prev`, then O(1) unlink |
| Delete given a node pointer | O(n) | The predecessor must still be found |
| Destroy | O(n) | Every node is freed |
| Extra memory per node | 1 pointer | `next` |

Keeping a `tail` pointer would make append O(1), but deleting the last node would still be O(n), because the new tail is its predecessor.
