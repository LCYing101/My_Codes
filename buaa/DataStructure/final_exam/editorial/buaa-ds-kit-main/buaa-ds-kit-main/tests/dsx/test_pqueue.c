#include <stdio.h>

#include "../../include/dsx/pqueue.h"

static int failures = 0;

#define CHECK(expr)                                                 \
    do {                                                            \
        if (!(expr)) {                                              \
            printf("FAIL: %s:%d: %s\n", __FILE__, __LINE__, #expr); \
            failures++;                                             \
        }                                                           \
    } while (0)

static inline int int_greater(int a, int b) { return a > b; }

DSX_DECLARE_PQUEUE(IntQueue, int)
DSX_DECLARE_PQUEUE(IntMaxQueue, int, int_greater)

int main(void) {
    IntQueue_PQueue queue;
    IntMaxQueue_PQueue max_queue;
    int out = 0;

    CHECK(IntQueue_init(0, 4) == DSX_INVALID);
    CHECK(IntQueue_init(&queue, 0) == DSX_INVALID);
    CHECK(IntQueue_init(&queue, 3) == DSX_OK);
    CHECK(queue.data != 0);
    CHECK(IntQueue_empty(&queue));
    CHECK(IntQueue_capacity(&queue) == 3);

    CHECK(IntQueue_push(&queue, 5) == DSX_OK);
    CHECK(IntQueue_push(&queue, 1) == DSX_OK);
    CHECK(IntQueue_push(&queue, 3) == DSX_OK);
    CHECK(IntQueue_full(&queue));
    CHECK(IntQueue_push(&queue, 2) == DSX_FULL);
    CHECK(IntQueue_peek(&queue, &out) == DSX_OK && out == 1);
    CHECK(IntQueue_peek(&queue, 0) == DSX_INVALID);
    CHECK(IntQueue_pop(&queue, &out) == DSX_OK && out == 1);
    CHECK(IntQueue_pop(&queue, &out) == DSX_OK && out == 3);
    CHECK(IntQueue_pop(&queue, &out) == DSX_OK && out == 5);
    CHECK(IntQueue_pop(&queue, &out) == DSX_EMPTY);

    CHECK(IntQueue_push(&queue, 8) == DSX_OK);
    IntQueue_clear(&queue);
    CHECK(IntQueue_size(&queue) == 0);

    IntQueue_destroy(&queue);
    CHECK(queue.data == 0 && queue.size == 0 && queue.capacity == 0);
    IntQueue_destroy(0);

    CHECK(IntMaxQueue_init(&max_queue, 3) == DSX_OK);
    CHECK(IntMaxQueue_push(&max_queue, 5) == DSX_OK);
    CHECK(IntMaxQueue_push(&max_queue, 1) == DSX_OK);
    CHECK(IntMaxQueue_push(&max_queue, 3) == DSX_OK);
    CHECK(IntMaxQueue_pop(&max_queue, &out) == DSX_OK && out == 5);
    IntMaxQueue_destroy(&max_queue);

    return failures == 0 ? 0 : 1;
}
