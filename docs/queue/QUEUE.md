# Queue

A **queue** follows the **FIFO** rule (*First In, First Out*): the first element added is the first one removed. Elements enter at the **back** and leave from the **front**.

Think of a line at the supermarket: new people join at the end, and the first in line is served first.

## Structure

After enqueuing 10, then 20, then 30:

```
         +----+----+----+
 out <-- | 10 | 20 | 30 | <-- in
         +----+----+----+
         front      back
```

10 was the first in, so it will be the first out.

## Operations

### Enqueue: add at the back (`queue_enqueue`)

Example: enqueue 40.

```
Before:  +----+----+----+
         | 10 | 20 | 30 |
         +----+----+----+
         front      back

After:   +----+----+----+----+
         | 10 | 20 | 30 | 40 |
         +----+----+----+----+
         front           back
                         (new)
```

### Dequeue: remove from the front (`queue_dequeue`)

The removed value is given back through `out`.

```
Before:  +----+----+----+----+
         | 10 | 20 | 30 | 40 |
         +----+----+----+----+
         front           back

After:   +----+----+----+
         | 20 | 30 | 40 |               out = 10
         +----+----+----+
         front      back
```

### Peek: read the front (`queue_peek`)

Copies the front value into `out`. The queue does not change.

### What if the queue is empty?

Dequeue and peek return `false` and leave `out` unchanged. Always check the result:

```c
int out;
if (queue_dequeue(q, &out)) {
    printf("%d\n", out);
}
```

## How it works inside

The queue uses a [doubly linked list](../linked-lists/DOUBLY-LINKED-LIST.md), plus a `size` counter. The **front is the head** of the list and the **back is the tail**:

```
[10] <--> [20] <--> [30]
 ^                   ^
head                tail
(front)             (back)
```

Why this list? Because it knows both ends, so adding at the tail and removing from the head are both O(1). Our singly linked list has no `tail`, so every enqueue would have to walk to the last node: O(n).

| Queue | List |
|---|---|
| Enqueue | `dll_append` |
| Dequeue | `dll_remove_head` |
| Peek | `dll_get_head` |

The `size` counter is updated at every successful enqueue and dequeue, so `queue_size` does not need to count the nodes.

## Complexity

| Operation | Time | Why |
|---|---|---|
| Enqueue | O(1) | Only touches the back |
| Dequeue / peek | O(1) | Only touch the front |
| Is empty | O(1) | Checks the head |
| Size | O(1) | Stored counter |
| Print / destroy | O(n) | Visits every element |

## Stack vs queue

| | Stack | Queue |
|---|---|---|
| Rule | LIFO | FIFO |
| Add | On top | At the back |
| Remove | From the top | From the front |
| Next one out | The newest | The oldest |
