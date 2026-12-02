# Stack

A **stack** is a collection that follows the **LIFO** rule (*Last In, First Out*): the last element pushed is the first one popped. You can only work on one end, called the **top**, like a pile of plates.

This stack is built on top of the [singly linked list](../linked-lists/SINGLY-LINKED-LIST.md). The **top of the stack is the head of the list**, because the head is the only end where a singly linked list can insert and remove in O(1).

## Layout

`stack` is an **opaque type**: users only see the functions in the header, while the struct is defined in the source file. It holds the underlying list and a `size` counter.

```mermaid
flowchart LR
    S["stack<br/>list | size: 3"] --> L["list<br/>head"]
    L --> A["data: 30<br/>next<br/>(top)"]
    A --> B["data: 20<br/>next"]
    B --> C["data: 10<br/>next<br/>(bottom)"]
    C --> N(["NULL"])
```

Pushing 10, then 20, then 30 leaves 30 on top: the most recent element is always at the head.

## Operations

| Function | What it does |
|---|---|
| `stack_create(void)` | Allocates an empty stack. Returns `NULL` on allocation failure |
| `stack_destroy(s)` | Frees the list, all of its nodes and the stack |
| `stack_push(s, value)` | Puts `value` on top |
| `stack_pop(s, &out)` | Removes the top and writes it to `out` |
| `stack_peek(s, &out)` | Writes the top to `out` without removing it |
| `stack_is_empty(s)` | `true` if the stack has no elements |
| `stack_size(s)` | Number of elements |
| `stack_print(s)` | Prints the elements from top to bottom (for debugging) |

### Push

`stack_push` is a **prepend** on the list (`sll_prepend`): the new node becomes the head, so it becomes the new top. `size` grows by one only if the insertion succeeds.

```mermaid
flowchart LR
    L["list<br/>head"] -. "head = new" .-> X["data: 40 (new top)<br/>next"]
    X -- "new.next = old top" --> A["data: 30<br/>next"]
    A --> B["data: 20<br/>next"] --> N(["NULL"])
```

### Pop

`stack_pop` removes the head of the list (`sll_remove_head`) and gives its value back through `out`. `size` shrinks by one only if a node was actually removed.

```mermaid
flowchart LR
    L["list<br/>head"] -. "head = head.next" .-> B["data: 20<br/>next<br/>(new top)"]
    L -- "old link" --> A["data: 30<br/>(popped, out = 30)"]
    A --> B
    B --> N(["NULL"])
    style A stroke-dasharray: 5 5
```

Popping the last element leaves `head` as `NULL`: the stack is empty again.

### Peek

`stack_peek` reads the head's value (`sll_get_head`) without changing anything.

### Underflow

Popping or peeking an **empty** stack is called *underflow*. Here it is not an error that crashes the program: the function returns `false` and leaves `*out` unchanged, so the caller can check the result.

```mermaid
flowchart LR
    P["stack_pop(s, &out)"] --> Q{"stack empty?"}
    Q -- yes --> F["return false<br/>out unchanged"]
    Q -- no --> T["out = top value<br/>remove top, size - 1<br/>return true"]
```

### Size

The stack keeps a `size` counter, updated on every successful push and pop. Thanks to it `stack_size` is **O(1)**, instead of the O(n) walk it would take to count the list's nodes.

## Complexity

| Operation | Time | Notes |
|---|---|---|
| Push | O(1) | Prepend on the list |
| Pop | O(1) | Remove the list's head |
| Peek | O(1) | Read the list's head |
| Is empty | O(1) | |
| Size | O(1) | Stored counter |
| Print | O(n) | Walks top to bottom |
| Destroy | O(n) | Every node is freed |
| Extra memory per element | 1 pointer | The node's `next` |

## Alternative: dynamic array

A stack can also be built on a **dynamic array** with the top at the last used index. Push and pop are still O(1) (push is *amortized* O(1), because the array is occasionally reallocated to grow). The array uses less memory per element and is more cache friendly, since elements are contiguous. The linked list never needs to reallocate, but every push is a separate allocation.

| | Linked list | Dynamic array |
|---|---|---|
| Push | O(1) | O(1) amortized |
| Pop / peek | O(1) | O(1) |
| Memory per element | value + 1 pointer | value only (plus unused capacity) |
| Allocations | One per push | Only when the array grows |
