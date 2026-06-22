#include <stdio.h>
#include <strutils.h>

#include "../../include/dsx/expr.h"

static int failures = 0;

#define CHECK(expr)                                                 \
    do {                                                            \
        if (!(expr)) {                                              \
            printf("FAIL: %s:%d: %s\n", __FILE__, __LINE__, #expr); \
            failures++;                                             \
        }                                                           \
    } while (0)

typedef struct ExprWalkStats {
    int count;
    int root_has_children;
} ExprWalkStats;

static void expr_visit(
    const DsxExprNode* node,
    const DsxExprNode* left,
    const DsxExprNode* right,
    int depth,
    void* ctx
) {
    ExprWalkStats* stats = (ExprWalkStats*)ctx;
    (void)node;
    stats->count++;
    if (depth == 0 && left != 0 && right != 0) stats->root_has_children = 1;
}

int main(void) {
    DsxExprNode* root = 0;
    ExprWalkStats stats = {0, 0};
    int value = 0;

    CHECK(dsx_expr_tree_from_infix("1 + 2 * (3 + 4)", &root) == DSX_OK);
    CHECK(dsx_expr_node_is_operator(root));
    CHECK(strcmp(dsx_expr_node_token(root), "+") == 0);
    CHECK(dsx_expr_node_left(root) != 0);
    CHECK(dsx_expr_node_right(root) != 0);
    CHECK(dsx_expr_tree_eval_int(root, &value) == DSX_OK);
    CHECK(value == 15);
    dsx_expr_tree_walk(root, DSX_EXPR_PREORDER, expr_visit, &stats);
    CHECK(stats.count == 7);
    CHECK(stats.root_has_children);
    dsx_expr_tree_destroy(root);

    root = 0;
    CHECK(dsx_expr_tree_from_prefix("+ 1 * 2 3", &root) == DSX_OK);
    CHECK(dsx_expr_tree_eval_int(root, &value) == DSX_OK);
    CHECK(value == 7);
    dsx_expr_tree_destroy(root);

    root = 0;
    CHECK(dsx_expr_tree_from_suffix("1 2 3 * +", &root) == DSX_OK);
    CHECK(dsx_expr_tree_eval_int(root, &value) == DSX_OK);
    CHECK(value == 7);
    dsx_expr_tree_destroy(root);

    root = 0;
    CHECK(dsx_expr_tree_from_infix("a + 1", &root) == DSX_OK);
    CHECK(dsx_expr_tree_eval_int(root, &value) == DSX_INVALID);
    dsx_expr_tree_destroy(root);

    return failures == 0 ? 0 : 1;
}
