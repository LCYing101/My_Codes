#include <stdio.h>
#include <stdlib.h>

#include "../../include/dsx/list.h"

static int failures = 0;

#define CHECK(expr)                                                 \
    do {                                                            \
        if (!(expr)) {                                              \
            printf("FAIL: %s:%d: %s\n", __FILE__, __LINE__, #expr); \
            failures++;                                             \
        }                                                           \
    } while (0)

typedef struct Values {
    int data[8];
    int size;
} Values;

typedef struct TrackedValue {
    int* value;
} TrackedValue;

static int tracked_constructs = 0;
static int tracked_destroys = 0;

static void append_int(int* value, void* ctx) {
    Values* values = (Values*)ctx;
    values->data[values->size++] = *value;
}

static int int_equal(const int* value, void* ctx) {
    return *value == *(int*)ctx;
}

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

DSX_DECLARE_FORWARD_LIST(IntFList, int)
DSX_DECLARE_LIST(IntList, int)
DSX_DECLARE_FORWARD_LIST(TrackedFList, TrackedValue, tracked_ops)
DSX_DECLARE_LIST(TrackedList, TrackedValue, tracked_ops)

static TrackedValue tracked_make(int value) {
    TrackedValue item;
    item.value = (int*)malloc(sizeof(int));
    if (item.value != 0) *item.value = value;
    tracked_constructs++;
    return item;
}

static void test_forward_list(void) {
    IntFList_ForwardList list;
    IntFList_ForwardListNode* node;
    Values values = {{0}, 0};
    int target;
    int out = 0;

    CHECK(IntFList_init(0) == DSX_INVALID);
    CHECK(IntFList_init(&list) == DSX_OK);
    CHECK(IntFList_empty(&list));
    CHECK(IntFList_push_back(&list, 1) == DSX_OK);
    CHECK(IntFList_push_back(&list, 3) == DSX_OK);
    CHECK(IntFList_push_front(&list, 0) == DSX_OK);
    CHECK(*IntFList_front(&list) == 0);
    CHECK(*IntFList_back(&list) == 3);
    target = 1;
    node = IntFList_find(&list, int_equal, &target);
    CHECK(node != 0);
    CHECK(IntFList_insert_after(&list, node, 2) == DSX_OK);
    IntFList_walk(&list, append_int, &values);
    CHECK(values.size == 4);
    CHECK(values.data[0] == 0 && values.data[1] == 1);
    CHECK(values.data[2] == 2 && values.data[3] == 3);
    CHECK(IntFList_remove_after(&list, node, &out) == DSX_OK && out == 2);
    CHECK(IntFList_pop_front(&list, &out) == DSX_OK && out == 0);
    CHECK(IntFList_pop_front(&list, 0) == DSX_OK);
    CHECK(IntFList_pop_front(&list, &out) == DSX_OK && out == 3);
    CHECK(IntFList_pop_front(&list, &out) == DSX_EMPTY);
    IntFList_destroy(&list);
    CHECK(list.head == 0 && list.tail == 0 && list.size == 0);
}

static void test_bidirectional_list(void) {
    IntList_List list;
    IntList_ListNode* node;
    Values forward = {{0}, 0};
    Values reverse = {{0}, 0};
    int target;
    int out = 0;

    CHECK(IntList_init(0) == DSX_INVALID);
    CHECK(IntList_init(&list) == DSX_OK);
    CHECK(IntList_push_back(&list, 2) == DSX_OK);
    CHECK(IntList_push_front(&list, 1) == DSX_OK);
    CHECK(IntList_push_back(&list, 4) == DSX_OK);
    target = 2;
    node = IntList_find(&list, int_equal, &target);
    CHECK(node != 0);
    CHECK(IntList_insert_after(&list, node, 3) == DSX_OK);
    IntList_walk(&list, append_int, &forward);
    CHECK(forward.size == 4);
    CHECK(forward.data[0] == 1 && forward.data[1] == 2);
    CHECK(forward.data[2] == 3 && forward.data[3] == 4);
    IntList_walk_reverse(&list, append_int, &reverse);
    CHECK(reverse.size == 4);
    CHECK(reverse.data[0] == 4 && reverse.data[1] == 3);
    CHECK(reverse.data[2] == 2 && reverse.data[3] == 1);
    target = 3;
    node = IntList_find(&list, int_equal, &target);
    CHECK(IntList_remove(&list, node, &out) == DSX_OK && out == 3);
    target = 4;
    node = IntList_find(&list, int_equal, &target);
    CHECK(IntList_insert_before(&list, node, 3) == DSX_OK);
    CHECK(IntList_pop_front(&list, &out) == DSX_OK && out == 1);
    CHECK(IntList_pop_back(&list, &out) == DSX_OK && out == 4);
    CHECK(IntList_pop_front(&list, 0) == DSX_OK);
    CHECK(IntList_pop_back(&list, &out) == DSX_OK && out == 3);
    CHECK(IntList_pop_back(&list, &out) == DSX_EMPTY);
    IntList_destroy(&list);
    CHECK(list.head == 0 && list.tail == 0 && list.size == 0);
}

static void test_tracked_lists(void) {
    TrackedFList_ForwardList flist;
    TrackedList_List list;
    TrackedList_ListNode* node;
    TrackedValue a;
    TrackedValue b;
    TrackedValue c;
    TrackedValue d;
    TrackedValue out;

    CHECK(TrackedFList_init(&flist) == DSX_OK);
    a = tracked_make(11);
    b = tracked_make(22);
    CHECK(TrackedFList_push_back_copy(&flist, &a) == DSX_OK);
    CHECK(TrackedFList_push_front_move(&flist, &b) == DSX_OK);
    CHECK(b.value == 0);
    CHECK(TrackedFList_pop_front(&flist, &out) == DSX_OK);
    CHECK(out.value != 0 && *out.value == 22);
    tracked_ops(DSX_OP_DESTROY, &out, 0);
    CHECK(TrackedFList_pop_front(&flist, 0) == DSX_OK);
    tracked_ops(DSX_OP_DESTROY, &a, 0);
    tracked_ops(DSX_OP_DESTROY, &b, 0);
    TrackedFList_destroy(&flist);

    CHECK(TrackedList_init(&list) == DSX_OK);
    c = tracked_make(33);
    d = tracked_make(44);
    CHECK(TrackedList_push_back_copy(&list, &c) == DSX_OK);
    CHECK(TrackedList_push_back_move(&list, &d) == DSX_OK);
    CHECK(d.value == 0);
    node = list.tail;
    CHECK(TrackedList_remove(&list, node, &out) == DSX_OK);
    CHECK(out.value != 0 && *out.value == 44);
    tracked_ops(DSX_OP_DESTROY, &out, 0);
    CHECK(TrackedList_pop_front(&list, 0) == DSX_OK);
    tracked_ops(DSX_OP_DESTROY, &c, 0);
    tracked_ops(DSX_OP_DESTROY, &d, 0);
    TrackedList_destroy(&list);

    CHECK(tracked_constructs == tracked_destroys);
}

int main(void) {
    test_forward_list();
    test_bidirectional_list();
    test_tracked_lists();
    return failures == 0 ? 0 : 1;
}
