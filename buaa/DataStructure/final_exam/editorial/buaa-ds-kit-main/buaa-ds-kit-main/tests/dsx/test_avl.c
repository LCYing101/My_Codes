#include <stdio.h>

#include "../../include/dsx/avl.h"

static int failures = 0;

#define CHECK(expr)                                                 \
    do {                                                            \
        if (!(expr)) {                                              \
            printf("FAIL: %s:%d: %s\n", __FILE__, __LINE__, #expr); \
            failures++;                                             \
        }                                                           \
    } while (0)

static inline int int_greater(int a, int b) { return a > b; }

DSX_DECLARE_AVL(IntAvl, int)
DSX_DECLARE_AVL(IntAvlDesc, int, int_greater)

typedef struct IntCollect {
    int data[16];
    int count;
} IntCollect;

static void collect_int(int* value, void* ctx) {
    IntCollect* collect = (IntCollect*)ctx;
    collect->data[collect->count++] = *value;
}

int main(void) {
    IntAvl_Node* avl = 0;
    IntAvlDesc_Node* desc = 0;
    IntCollect collect = {{0}, 0};

    CHECK(IntAvl_insert(&avl, 1) == DSX_OK);
    CHECK(IntAvl_insert(&avl, 2) == DSX_OK);
    CHECK(IntAvl_insert(&avl, 3) == DSX_OK);
    CHECK(avl != 0 && avl->data == 2);
    CHECK(IntAvl_insert(&avl, 2) == DSX_OK);
    CHECK(IntAvl_search(avl, 2) != 0);

    IntAvl_preorder(avl, collect_int, &collect);
    CHECK(collect.count == 3);
    collect.count = 0;
    IntAvl_inorder(avl, collect_int, &collect);
    CHECK(collect.count == 3);
    CHECK(collect.data[0] == 1 && collect.data[1] == 2 && collect.data[2] == 3);
    collect.count = 0;
    IntAvl_postorder(avl, collect_int, &collect);
    CHECK(collect.count == 3);

    CHECK(IntAvl_remove(&avl, 2) == DSX_OK);
    CHECK(IntAvl_search(avl, 2) == 0);
    CHECK(IntAvl_remove(&avl, 9) == DSX_NOT_FOUND);
    IntAvl_destroy(avl);
    IntAvl_destroy(0);

    CHECK(IntAvlDesc_insert(&desc, 1) == DSX_OK);
    CHECK(IntAvlDesc_insert(&desc, 2) == DSX_OK);
    CHECK(IntAvlDesc_insert(&desc, 3) == DSX_OK);
    collect.count = 0;
    IntAvlDesc_inorder(desc, collect_int, &collect);
    CHECK(collect.count == 3);
    CHECK(collect.data[0] == 3 && collect.data[1] == 2 && collect.data[2] == 1);
    CHECK(IntAvlDesc_search(desc, 2) != 0);
    IntAvlDesc_destroy(desc);

    return failures == 0 ? 0 : 1;
}
