#include <stdio.h>
#include <stdlib.h>

#include "../../include/dsx/stack.h"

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

DSX_DECLARE_STACK(IntStack, int)
DSX_DECLARE_STACK(TrackedStack, TrackedValue, tracked_ops)

static TrackedValue tracked_make(int value) {
    TrackedValue item;
    item.value = (int*)malloc(sizeof(int));
    if (item.value != 0) *item.value = value;
    tracked_constructs++;
    return item;
}

int main(void) {
    IntStack_Stack ints;
    TrackedStack_Stack tracked;
    TrackedValue a;
    TrackedValue b;
    TrackedValue out;
    int value = 0;

    CHECK(IntStack_init(0, 0) == DSX_INVALID);
    CHECK(IntStack_init(&ints, -1) == DSX_INVALID);
    CHECK(IntStack_init(&ints, 0) == DSX_OK);
    CHECK(IntStack_capacity(&ints) == 1);
    CHECK(IntStack_empty(&ints));
    CHECK(IntStack_push(&ints, 10) == DSX_OK);
    CHECK(IntStack_push(&ints, 20) == DSX_OK);
    CHECK(IntStack_push(&ints, 30) == DSX_OK);
    CHECK(IntStack_size(&ints) == 3);
    CHECK(IntStack_capacity(&ints) >= 3);
    CHECK(IntStack_peek(&ints, &value) == DSX_OK && value == 30);
    CHECK(IntStack_pop(&ints, &value) == DSX_OK && value == 30);
    CHECK(IntStack_pop(&ints, &value) == DSX_OK && value == 20);
    CHECK(IntStack_pop(&ints, 0) == DSX_OK);
    CHECK(IntStack_pop(&ints, &value) == DSX_EMPTY);
    CHECK(IntStack_reserve(&ints, 8) == DSX_OK);
    CHECK(IntStack_capacity(&ints) >= 8);
    IntStack_clear(&ints);
    CHECK(IntStack_empty(&ints));
    IntStack_destroy(&ints);
    CHECK(ints.data == 0 && ints.size == 0 && ints.capacity == 0);

    CHECK(TrackedStack_init(&tracked, 0) == DSX_OK);
    a = tracked_make(11);
    b = tracked_make(22);
    CHECK(TrackedStack_push_copy(&tracked, &a) == DSX_OK);
    CHECK(TrackedStack_push_move(&tracked, &b) == DSX_OK);
    CHECK(b.value == 0);
    CHECK(TrackedStack_peek(&tracked, &out) == DSX_OK);
    CHECK(out.value != 0 && *out.value == 22);
    tracked_ops(DSX_OP_DESTROY, &out, 0);
    CHECK(TrackedStack_pop(&tracked, &out) == DSX_OK);
    CHECK(out.value != 0 && *out.value == 22);
    tracked_ops(DSX_OP_DESTROY, &out, 0);
    CHECK(TrackedStack_pop(&tracked, 0) == DSX_OK);
    tracked_ops(DSX_OP_DESTROY, &a, 0);
    tracked_ops(DSX_OP_DESTROY, &b, 0);
    TrackedStack_destroy(&tracked);
    CHECK(tracked_constructs == tracked_destroys);

    return failures == 0 ? 0 : 1;
}
