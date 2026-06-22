#include <stdio.h>
#include <stdlib.h>

#include "../../include/dsx/vector.h"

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
static int tracked_copy_assigns = 0;
static int tracked_move_assigns = 0;

static inline void tracked_ops(
    DsxVectorOp op, const TrackedValue* src, TrackedValue* dest
) {
    TrackedValue* mutable_src;
    switch (op) {
    case OPS_DEFAULT_CONSTRUCT:
        dest->value = (int*)malloc(sizeof(int));
        if (dest->value != 0) *dest->value = 0;
        tracked_constructs++;
        break;
    case OPS_COPY_CONSTRUCT:
        dest->value = (int*)malloc(sizeof(int));
        if (dest->value != 0) *dest->value = *src->value;
        tracked_constructs++;
        break;
    case OPS_MOVE_CONSTRUCT:
        mutable_src = (TrackedValue*)src;
        dest->value = mutable_src->value;
        mutable_src->value = 0;
        tracked_constructs++;
        break;
    case OPS_DESTROY:
        mutable_src = (TrackedValue*)src;
        free(mutable_src->value);
        mutable_src->value = 0;
        tracked_destroys++;
        break;
    case OPS_COPY_ASSIGN:
        if (dest->value == 0) {
            dest->value = (int*)malloc(sizeof(int));
        }
        if (dest->value != 0) *dest->value = *src->value;
        tracked_copy_assigns++;
        break;
    case OPS_MOVE_ASSIGN:
        mutable_src = (TrackedValue*)src;
        free(dest->value);
        dest->value = mutable_src->value;
        mutable_src->value = 0;
        tracked_move_assigns++;
        break;
    }
}

DSX_DECLARE_VECTOR(IntVector, int)
DSX_DECLARE_VECTOR(TrackedVector, TrackedValue, tracked_ops)

static TrackedValue tracked_make(int value) {
    TrackedValue item;
    item.value = (int*)malloc(sizeof(int));
    if (item.value != 0) *item.value = value;
    tracked_constructs++;
    return item;
}

int main(void) {
    IntVector_Vector ints;
    TrackedVector_Vector tracked;
    TrackedValue a;
    TrackedValue b;
    TrackedValue c;
    TrackedValue d;
    TrackedValue out;
    int value = 0;
    int moved_value = 0;

    CHECK(IntVector_init(0, 0) == DSX_INVALID);
    CHECK(IntVector_init(&ints, -1) == DSX_INVALID);
    CHECK(IntVector_init(&ints, 0) == DSX_OK);
    CHECK(ints.data != 0);
    CHECK(IntVector_capacity(&ints) == 1);
    CHECK(IntVector_empty(&ints));
    CHECK(IntVector_push_back(&ints, 10) == DSX_OK);
    CHECK(IntVector_push_back(&ints, 30) == DSX_OK);
    CHECK(IntVector_insert(&ints, 1, 20) == DSX_OK);
    CHECK(IntVector_size(&ints) == 3);
    CHECK(IntVector_get(&ints, 0, &value) == DSX_OK && value == 10);
    CHECK(IntVector_get(&ints, 1, &value) == DSX_OK && value == 20);
    CHECK(IntVector_get(&ints, 2, &value) == DSX_OK && value == 30);
    CHECK(*IntVector_at(&ints, 2) == 30);
    CHECK(IntVector_at(&ints, 3) == 0);
    CHECK(IntVector_set(&ints, 1, 25) == DSX_OK);
    CHECK(IntVector_remove_at(&ints, 1, &value) == DSX_OK && value == 25);
    CHECK(IntVector_pop_back(&ints, &value) == DSX_OK && value == 30);
    CHECK(IntVector_pop_back(&ints, 0) == DSX_OK);
    CHECK(IntVector_pop_back(&ints, &value) == DSX_EMPTY);
    CHECK(IntVector_reserve(&ints, 8) == DSX_OK);
    CHECK(IntVector_capacity(&ints) >= 8);
    CHECK(IntVector_resize(&ints, 3) == DSX_OK);
    CHECK(IntVector_size(&ints) == 3);
    CHECK(IntVector_get(&ints, 2, &value) == DSX_OK && value == 0);
    CHECK(IntVector_resize(&ints, 1) == DSX_OK);
    CHECK(IntVector_size(&ints) == 1);
    CHECK(IntVector_get(&ints, -1, &value) == DSX_INVALID);
    CHECK(IntVector_insert(&ints, 3, 7) == DSX_INVALID);
    IntVector_clear(&ints);
    CHECK(IntVector_empty(&ints));
    IntVector_destroy(&ints);
    CHECK(ints.data == 0 && ints.size == 0 && ints.capacity == 0);
    IntVector_destroy(0);

    CHECK(TrackedVector_init(&tracked, 0) == DSX_OK);
    a = tracked_make(11);
    b = tracked_make(22);
    c = tracked_make(33);
    CHECK(TrackedVector_push_back_copy(&tracked, &a) == DSX_OK);
    CHECK(TrackedVector_push_back_move(&tracked, &b) == DSX_OK);
    CHECK(b.value == 0);
    CHECK(TrackedVector_insert_copy(&tracked, 1, &c) == DSX_OK);
    CHECK(*TrackedVector_at(&tracked, 0)->value == 11);
    CHECK(*TrackedVector_at(&tracked, 1)->value == 33);
    CHECK(*TrackedVector_at(&tracked, 2)->value == 22);
    moved_value = 44;
    d = tracked_make(moved_value);
    CHECK(TrackedVector_set_copy(&tracked, 1, &d) == DSX_OK);
    CHECK(*TrackedVector_at(&tracked, 1)->value == 44);
    CHECK(tracked_copy_assigns > 0);
    CHECK(TrackedVector_remove_at(&tracked, 1, &out) == DSX_OK);
    CHECK(out.value != 0 && *out.value == 44);
    tracked_ops(OPS_DESTROY, &out, 0);
    CHECK(TrackedVector_pop_back(&tracked, &out) == DSX_OK);
    CHECK(out.value != 0 && *out.value == 22);
    tracked_ops(OPS_DESTROY, &out, 0);
    CHECK(TrackedVector_resize(&tracked, 3) == DSX_OK);
    CHECK(TrackedVector_size(&tracked) == 3);
    CHECK(*TrackedVector_at(&tracked, 1)->value == 0);
    CHECK(TrackedVector_set_move(&tracked, 1, &c) == DSX_OK);
    CHECK(c.value == 0);
    CHECK(tracked_move_assigns > 0);
    tracked_ops(OPS_DESTROY, &a, 0);
    tracked_ops(OPS_DESTROY, &b, 0);
    tracked_ops(OPS_DESTROY, &c, 0);
    tracked_ops(OPS_DESTROY, &d, 0);
    TrackedVector_destroy(&tracked);
    CHECK(tracked_constructs == tracked_destroys);

    return failures == 0 ? 0 : 1;
}
