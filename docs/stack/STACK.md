# Stack

A **stack** follows the **LIFO** rule (*Last In, First Out*): the last element added is the first one removed. You can only work on one end, the **top**.

Think of a pile of plates: you add and take plates only from the top.

## Structure

After pushing 10, then 20, then 30:

```
        +----+
top --> | 30 |   last in, first out
        +----+
        | 20 |
        +----+
        | 10 |   first in, last out
        +----+
```

## Operations

### Push: add on top (`stack_push`)

```
     Before               After push 40

                               +----+
                       top --> | 40 |   new
        +----+                 +----+
top --> | 30 |                 | 30 |
        +----+                 +----+
        | 20 |                 | 20 |
        +----+                 +----+
        | 10 |                 | 10 |
        +----+                 +----+
```

### Pop: remove from the top (`stack_pop`)

The removed value is given back through `out`.

```
     Before                After pop

        +----+
top --> | 40 |                          out = 40
        +----+                 +----+
        | 30 |         top --> | 30 |
        +----+                 +----+
        | 20 |                 | 20 |
        +----+                 +----+
        | 10 |                 | 10 |
        +----+                 +----+
```

### Peek: read the top (`stack_peek`)

Copies the top value into `out`. The stack does not change.

### What if the stack is empty?

Pop and peek return `false` and leave `out` unchanged. Always check the result:

```c
int out;
if (stack_pop(s, &out)) {
    printf("%d\n", out);
}
```

## How it works inside

The stack uses a [singly linked list](../linked-lists/SINGLY-LINKED-LIST.md), plus a `size` counter. The **top of the stack is the head of the list**:

```
head --> [30] --> [20] --> [10] --> NULL
         top              bottom
```

Why the head? Because adding and removing there is O(1).

| Stack | List |
|---|---|
| Push | `sll_prepend` |
| Pop | `sll_remove_head` |
| Peek | `sll_get_head` |

The `size` counter is updated at every successful push and pop, so `stack_size` does not need to count the nodes.

## Complexity

| Operation | Time | Why |
|---|---|---|
| Push / pop / peek | O(1) | Only touch the top |
| Is empty | O(1) | Checks the head |
| Size | O(1) | Stored counter |
| Print / destroy | O(n) | Visits every element |
