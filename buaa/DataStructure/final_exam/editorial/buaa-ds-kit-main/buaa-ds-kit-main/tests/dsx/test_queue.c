#include <stdio.h>
#include <stdlib.h>

#include "../../include/dsx/queue.h"

static int failures = 0;

#define CHECK(expr)                                                 \
    do {                                                            \
        if (!(expr)) {                                              \
            printf("FAIL: %s:%d: %s\n", __FILE__, __LINE__, #expr); \
            failures++;                                             \
        }                                                           \
    } while (0)

typedef struct TrackedValue {
    int* value;
} TrackedValue;

static int tracked_constructs = 0;
static int tracked_destroys = 0;

static inline void tracked_ops(
    DsxElementOp op, const TrackedValue* src, TrackedValue* dest
) {
    TrackedValue* mutable_src;
    switch (op) {
    case DSX_OP_DEFAULT_CONSTRUCT:
        dest->value = (int*)malloc(sizeof(int));
        if (dest->value != 0) *dest->value = 0;
        tracked_constructs++;
        break;
    case DSX_OP_COPY_CONSTRUCT:
        dest->value = (int*)malloc(sizeof(int));
        if (dest->value != 0) *dest->value = *src->value;
        tracked_constructs++;
        break;
    case DSX_OP_MOVE_CONSTRUCT:
        mutable_src = (TrackedValue*)src;
        dest->value = mutable_src->value;
        mutable_src->value = 0;
        tracked_constructs++;
        break;
    case DSX_OP_DESTROY:
        mutable_src = (TrackedValue*)src;
        free(mutable_src->value);
        mutable_src->value = 0;
        tracked_destroys++;
        break;
    case DSX_OP_COPY_ASSIGN:
        if (dest->value == 0) dest->value = (int*)malloc(sizeof(int));
        if (dest->value != 0) *dest->value = *src->value;
        break;
    case DSX_OP_MOVE_ASSIGN:
        mutable_src = (TrackedValue*)src;
        free(dest->value);
        dest->value = mutable_src->value;
        mutable_src->value = 0;
        break;
    }
}

DSX_DECLARE_QUEUE(IntQueue, int)
DSX_DECLARE_QUEUE(TrackedQueue, TrackedValue, tracked_ops)

static TrackedValue tracked_make(int value) {
    TrackedValue item;
    item.value = (int*)malloc(sizeof(int));
    if (item.value != 0) *item.value = value;
    tracked_constructs++;
    return item;
}

int main(void) {
    IntQueue_Queue ints;
    TrackedQueue_Queue tracked;
    TrackedValue a;
    TrackedValue b;
    TrackedValue out;
    int value = 0;

    CHECK(IntQueue_init(0, 0) == DSX_INVALID);
    CHECK(IntQueue_init(&ints, -1) == DSX_INVALID);
    CHECK(IntQueue_init(&ints, 2) == DSX_OK);
    CHECK(IntQueue_empty(&ints));
    CHECK(IntQueue_enqueue(&ints, 1) == DSX_OK);
    CHECK(IntQueue_enqueue(&ints, 2) == DSX_OK);
    CHECK(IntQueue_dequeue(&ints, &value) == DSX_OK && value == 1);
    CHECK(IntQueue_enqueue(&ints, 3) == DSX_OK);
    CHECK(IntQueue_enqueue(&ints, 4) == DSX_OK);
    CHECK(IntQueue_capacity(&ints) >= 3);
    CHECK(IntQueue_peek(&ints, &value) == DSX_OK && value == 2);
    CHECK(IntQueue_dequeue(&ints, &value) == DSX_OK && value == 2);
    CHECK(IntQueue_dequeue(&ints, &value) == DSX_OK && value == 3);
    CHECK(IntQueue_dequeue(&ints, &value) == DSX_OK && value == 4);
    CHECK(IntQueue_dequeue(&ints, &value) == DSX_EMPTY);
    CHECK(IntQueue_reserve(&ints, 8) == DSX_OK);
    CHECK(IntQueue_capacity(&ints) >= 8);
    IntQueue_clear(&ints);
    CHECK(IntQueue_empty(&ints));
    IntQueue_destroy(&ints);
    CHECK(ints.data == 0 && ints.size == 0 && ints.capacity == 0);

    CHECK(TrackedQueue_init(&tracked, 1) == DSX_OK);
    a = tracked_make(11);
    b = tracked_make(22);
    CHECK(TrackedQueue_enqueue_copy(&tracked, &a) == DSX_OK);
    CHECK(TrackedQueue_enqueue_move(&tracked, &b) == DSX_OK);
    CHECK(b.value == 0);
    CHECK(TrackedQueue_peek(&tracked, &out) == DSX_OK);
    CHECK(out.value != 0 && *out.value == 11);
    tracked_ops(DSX_OP_DESTROY, &out, 0);
    CHECK(TrackedQueue_dequeue(&tracked, 0) == DSX_OK);
    CHECK(TrackedQueue_dequeue(&tracked, &out) == DSX_OK);
    CHECK(out.value != 0 && *out.value == 22);
    tracked_ops(DSX_OP_DESTROY, &out, 0);
    tracked_ops(DSX_OP_DESTROY, &a, 0);
    tracked_ops(DSX_OP_DESTROY, &b, 0);
    TrackedQueue_destroy(&tracked);
    CHECK(tracked_constructs == tracked_destroys);

    return failures == 0 ? 0 : 1;
}
