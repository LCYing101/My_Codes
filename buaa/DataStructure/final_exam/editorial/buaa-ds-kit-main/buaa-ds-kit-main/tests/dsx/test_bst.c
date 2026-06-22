#include <stdio.h>

#include "../../include/dsx/bst.h"

static int failures = 0;

#define CHECK(expr)                                                 \
    do {                                                            \
        if (!(expr)) {                                              \
            printf("FAIL: %s:%d: %s\n", __FILE__, __LINE__, #expr); \
            failures++;                                             \
        }                                                           \
    } while (0)

static inline int int_greater(int a, int b) { return a > b; }

DSX_DECLARE_BST(IntBst, int)
DSX_DECLARE_BST(IntBstDesc, int, int_greater)

typedef struct IntCollect {
    int data[16];
    int count;
} IntCollect;

static void collect_int(int* value, void* ctx) {
    IntCollect* collect = (IntCollect*)ctx;
    collect->data[collect->count++] = *value;
}

int main(void) {
    IntBst_Node* bst = 0;
    IntBstDesc_Node* desc = 0;
    IntCollect collect = {{0}, 0};

    CHECK(IntBst_insert(&bst, 3) == DSX_OK);
    CHECK(IntBst_insert(&bst, 1) == DSX_OK);
    CHECK(IntBst_insert(&bst, 4) == DSX_OK);
    CHECK(IntBst_insert(&bst, 3) == DSX_OK);
    CHECK(IntBst_search(bst, 1) != 0);
    CHECK(IntBst_search(bst, 9) == 0);

    IntBst_preorder(bst, collect_int, &collect);
    CHECK(collect.count == 3);
    collect.count = 0;
    IntBst_inorder(bst, collect_int, &collect);
    CHECK(collect.count == 3);
    CHECK(collect.data[0] == 1 && collect.data[1] == 3 && collect.data[2] == 4);
    collect.count = 0;
    IntBst_postorder(bst, collect_int, &collect);
    CHECK(collect.count == 3);

    CHECK(IntBst_remove(&bst, 3) == DSX_OK);
    CHECK(IntBst_search(bst, 3) == 0);
    CHECK(IntBst_remove(&bst, 9) == DSX_NOT_FOUND);
    IntBst_destroy(bst);
    IntBst_destroy(0);

    CHECK(IntBstDesc_insert(&desc, 1) == DSX_OK);
    CHECK(IntBstDesc_insert(&desc, 3) == DSX_OK);
    CHECK(IntBstDesc_insert(&desc, 2) == DSX_OK);
    collect.count = 0;
    IntBstDesc_inorder(desc, collect_int, &collect);
    CHECK(collect.count == 3);
    CHECK(collect.data[0] == 3 && collect.data[1] == 2 && collect.data[2] == 1);
    CHECK(IntBstDesc_search(desc, 2) != 0);
    IntBstDesc_destroy(desc);

    return failures == 0 ? 0 : 1;
}
