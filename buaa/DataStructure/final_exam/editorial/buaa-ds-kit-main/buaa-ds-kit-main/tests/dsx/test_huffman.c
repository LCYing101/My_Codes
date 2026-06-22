#include <stdio.h>

#include "../../include/dsx/huffman.h"

static int failures = 0;

#define CHECK(expr)                                                 \
    do {                                                            \
        if (!(expr)) {                                              \
            printf("FAIL: %s:%d: %s\n", __FILE__, __LINE__, #expr); \
            failures++;                                             \
        }                                                           \
    } while (0)

static inline int int_less(int a, int b) { return a < b; }

DSX_DECLARE_HUFFMAN(IntHuff, int)
DSX_DECLARE_HUFFMAN(IntHuffCmp, int, int_less)

int main(void) {
    int weights[] = {7, 5, 2, 4};
    IntHuff_Node* huff;
    IntHuffCmp_Node* huff_cmp;

    CHECK(IntHuff_build(0, 4) == 0);
    CHECK(IntHuff_build(weights, 0) == 0);

    huff = IntHuff_build(weights, 4);
    CHECK(huff != 0);
    CHECK(IntHuff_weighted_path_length(huff) == 35);
    IntHuff_destroy(huff);
    IntHuff_destroy(0);

    huff_cmp = IntHuffCmp_build(weights, 4);
    CHECK(huff_cmp != 0);
    CHECK(IntHuffCmp_weighted_path_length(huff_cmp) == 35);
    IntHuffCmp_destroy(huff_cmp);

    return failures == 0 ? 0 : 1;
}
