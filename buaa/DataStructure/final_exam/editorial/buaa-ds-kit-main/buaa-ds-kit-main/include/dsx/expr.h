#ifndef DSX_EXPR_H
#define DSX_EXPR_H

#include <stdlib.h>

#include "common.h"

typedef enum DsxExprWalkOrder {
    DSX_EXPR_PREORDER = 0,
    DSX_EXPR_INORDER,
    DSX_EXPR_POSTORDER
} DsxExprWalkOrder;

typedef struct DsxExprNode {
    char* token;
    struct DsxExprNode* left;
    struct DsxExprNode* right;
} DsxExprNode;

typedef void (*DsxExprVisit)(
    const DsxExprNode* node,
    const DsxExprNode* left,
    const DsxExprNode* right,
    int depth,
    void* ctx
);

static inline int _dsx_expr_is_operator_token(const char* token) {
    return token != 0 && token[1] == '\0'
           && (token[0] == '+' || token[0] == '-' || token[0] == '*'
               || token[0] == '/' || token[0] == '^');
}

static inline int dsx_expr_node_is_operator(const DsxExprNode* node) {
    return node != 0 && _dsx_expr_is_operator_token(node->token);
}

static inline const char* dsx_expr_node_token(const DsxExprNode* node) {
    return node == 0 ? 0 : node->token;
}

static inline const DsxExprNode* dsx_expr_node_left(const DsxExprNode* node) {
    return node == 0 ? 0 : node->left;
}

static inline const DsxExprNode* dsx_expr_node_right(const DsxExprNode* node) {
    return node == 0 ? 0 : node->right;
}

static inline char* _dsx_expr_strdup_range(const char* first, int len) {
    char* s;
    int i;
    if (first == 0 || len < 0) return 0;
    s = (char*)malloc((size_t)len + 1U);
    if (s == 0) return 0;
    for (i = 0; i < len; i++) s[i] = first[i];
    s[len] = '\0';
    return s;
}

static inline DsxExprNode* _dsx_expr_new_node_copy(const char* token) {
    DsxExprNode* node;
    int len = 0;
    if (token == 0) return 0;
    while (token[len] != '\0') len++;
    node = (DsxExprNode*)malloc(sizeof(DsxExprNode));
    if (node == 0) return 0;
    node->token = _dsx_expr_strdup_range(token, len);
    if (node->token == 0) {
        free(node);
        return 0;
    }
    node->left = 0;
    node->right = 0;
    return node;
}

static inline void dsx_expr_tree_destroy(DsxExprNode* root) {
    if (root == 0) return;
    dsx_expr_tree_destroy(root->left);
    dsx_expr_tree_destroy(root->right);
    free(root->token);
    free(root);
}

static inline int _dsx_expr_is_space(char c) {
    return c == ' ' || c == '\n' || c == '\t' || c == '\r';
}

static inline int _dsx_expr_is_digit(char c) { return c >= '0' && c <= '9'; }

static inline int _dsx_expr_is_alpha(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}

static inline int _dsx_expr_is_alnum(char c) {
    return _dsx_expr_is_alpha(c) || _dsx_expr_is_digit(c);
}

static inline int _dsx_expr_precedence(const char* token) {
    if (token == 0 || token[1] != '\0') return 0;
    if (token[0] == '+' || token[0] == '-') return 1;
    if (token[0] == '*' || token[0] == '/') return 2;
    if (token[0] == '^') return 3;
    return 0;
}

static inline int _dsx_expr_right_assoc(const char* token) {
    return token != 0 && token[0] == '^' && token[1] == '\0';
}

static inline void _dsx_expr_free_tokens(char** tokens, int count) {
    int i;
    if (tokens == 0) return;
    for (i = 0; i < count; i++) free(tokens[i]);
    free(tokens);
}

static inline int _dsx_expr_token_len(const char* s) {
    int n = 0;
    while (s != 0 && s[n] != '\0') n++;
    return n;
}

static inline DsxStatus _dsx_expr_push_token(
    char*** tokens, int* count, int* cap, const char* first, int len
) {
    char** next;
    int new_cap;
    if (*count >= *cap) {
        new_cap = *cap == 0 ? 16 : *cap * 2;
        next = (char**)realloc(*tokens, sizeof(char*) * (size_t)new_cap);
        if (next == 0) return DSX_NOMEM;
        *tokens = next;
        *cap = new_cap;
    }
    (*tokens)[*count] = _dsx_expr_strdup_range(first, len);
    if ((*tokens)[*count] == 0) return DSX_NOMEM;
    (*count)++;
    return DSX_OK;
}

static inline DsxStatus _dsx_expr_tokenize(
    const char* expr, char*** out_tokens, int* out_count
) {
    char** tokens = 0;
    int count = 0, cap = 0, i = 0, start;
    DsxStatus status;
    if (expr == 0 || out_tokens == 0 || out_count == 0) return DSX_INVALID;
    while (expr[i] != '\0') {
        if (_dsx_expr_is_space(expr[i])) {
            i++;
        } else if (_dsx_expr_is_digit(expr[i])) {
            start = i;
            while (_dsx_expr_is_digit(expr[i])) i++;
            status = _dsx_expr_push_token(
                &tokens, &count, &cap, expr + start, i - start
            );
            if (status != DSX_OK) {
                _dsx_expr_free_tokens(tokens, count);
                return status;
            }
        } else if (_dsx_expr_is_alpha(expr[i])) {
            start = i;
            while (_dsx_expr_is_alnum(expr[i])) i++;
            status = _dsx_expr_push_token(
                &tokens, &count, &cap, expr + start, i - start
            );
            if (status != DSX_OK) {
                _dsx_expr_free_tokens(tokens, count);
                return status;
            }
        } else if (expr[i] == '+' || expr[i] == '-' || expr[i] == '*'
                   || expr[i] == '/' || expr[i] == '^' || expr[i] == '('
                   || expr[i] == ')') {
            status = _dsx_expr_push_token(&tokens, &count, &cap, expr + i, 1);
            if (status != DSX_OK) {
                _dsx_expr_free_tokens(tokens, count);
                return status;
            }
            i++;
        } else {
            _dsx_expr_free_tokens(tokens, count);
            return DSX_INVALID;
        }
    }
    *out_tokens = tokens;
    *out_count = count;
    return DSX_OK;
}

static inline int _dsx_expr_is_operand_token(const char* token) {
    return token != 0 && !_dsx_expr_is_operator_token(token)
           && !(token[0] == '(' && token[1] == '\0')
           && !(token[0] == ')' && token[1] == '\0');
}

static inline DsxStatus _dsx_expr_to_postfix(
    char** tokens, int count, char*** out, int* out_count
) {
    char** output = 0;
    char** stack = 0;
    int out_n = 0, out_cap = 0, top = 0, i;
    DsxStatus status;
    stack = (char**)malloc(sizeof(char*) * (size_t)(count > 0 ? count : 1));
    if (stack == 0) return DSX_NOMEM;
    for (i = 0; i < count; i++) {
        if (_dsx_expr_is_operand_token(tokens[i])) {
            status = _dsx_expr_push_token(
                &output,
                &out_n,
                &out_cap,
                tokens[i],
                _dsx_expr_token_len(tokens[i])
            );
            if (status != DSX_OK) {
                free(stack);
                _dsx_expr_free_tokens(output, out_n);
                return status;
            }
        } else if (tokens[i][0] == '(' && tokens[i][1] == '\0') {
            stack[top++] = tokens[i];
        } else if (tokens[i][0] == ')' && tokens[i][1] == '\0') {
            while (
                top > 0
                && !(stack[top - 1][0] == '(' && stack[top - 1][1] == '\0')
            ) {
                status = _dsx_expr_push_token(
                    &output, &out_n, &out_cap, stack[--top], 1
                );
                if (status != DSX_OK) {
                    free(stack);
                    _dsx_expr_free_tokens(output, out_n);
                    return status;
                }
            }
            if (top == 0) {
                free(stack);
                _dsx_expr_free_tokens(output, out_n);
                return DSX_INVALID;
            }
            top--;
        } else if (_dsx_expr_is_operator_token(tokens[i])) {
            while (
                top > 0 && _dsx_expr_is_operator_token(stack[top - 1])
                && (_dsx_expr_precedence(stack[top - 1])
                        > _dsx_expr_precedence(tokens[i])
                    || (_dsx_expr_precedence(stack[top - 1])
                            == _dsx_expr_precedence(tokens[i])
                        && !_dsx_expr_right_assoc(tokens[i])))
            ) {
                status = _dsx_expr_push_token(
                    &output, &out_n, &out_cap, stack[--top], 1
                );
                if (status != DSX_OK) {
                    free(stack);
                    _dsx_expr_free_tokens(output, out_n);
                    return status;
                }
            }
            stack[top++] = tokens[i];
        } else {
            free(stack);
            _dsx_expr_free_tokens(output, out_n);
            return DSX_INVALID;
        }
    }
    while (top > 0) {
        if (stack[top - 1][0] == '(' && stack[top - 1][1] == '\0') {
            free(stack);
            _dsx_expr_free_tokens(output, out_n);
            return DSX_INVALID;
        }
        status =
            _dsx_expr_push_token(&output, &out_n, &out_cap, stack[--top], 1);
        if (status != DSX_OK) {
            free(stack);
            _dsx_expr_free_tokens(output, out_n);
            return status;
        }
    }
    free(stack);
    *out = output;
    *out_count = out_n;
    return DSX_OK;
}

static inline DsxStatus _dsx_expr_tree_from_suffix_tokens(
    char** tokens, int count, DsxExprNode** out
) {
    DsxExprNode** stack;
    DsxExprNode* node;
    int top = 0, i;
    if (out == 0) return DSX_INVALID;
    *out = 0;
    stack = (DsxExprNode**)malloc(
        sizeof(DsxExprNode*) * (size_t)(count > 0 ? count : 1)
    );
    if (stack == 0) return DSX_NOMEM;
    for (i = 0; i < count; i++) {
        node = _dsx_expr_new_node_copy(tokens[i]);
        if (node == 0) {
            while (top > 0) dsx_expr_tree_destroy(stack[--top]);
            free(stack);
            return DSX_NOMEM;
        }
        if (_dsx_expr_is_operator_token(tokens[i])) {
            if (top < 2) {
                dsx_expr_tree_destroy(node);
                while (top > 0) dsx_expr_tree_destroy(stack[--top]);
                free(stack);
                return DSX_INVALID;
            }
            node->right = stack[--top];
            node->left = stack[--top];
        }
        stack[top++] = node;
    }
    if (top != 1) {
        while (top > 0) dsx_expr_tree_destroy(stack[--top]);
        free(stack);
        return DSX_INVALID;
    }
    *out = stack[0];
    free(stack);
    return DSX_OK;
}

static inline DsxStatus dsx_expr_tree_from_suffix(
    const char* expr, DsxExprNode** out
) {
    char** tokens = 0;
    int count = 0;
    DsxStatus status;
    if (out == 0) return DSX_INVALID;
    *out = 0;
    status = _dsx_expr_tokenize(expr, &tokens, &count);
    if (status != DSX_OK) return status;
    status = _dsx_expr_tree_from_suffix_tokens(tokens, count, out);
    _dsx_expr_free_tokens(tokens, count);
    return status;
}

static inline DsxStatus _dsx_expr_prefix_build(
    char** tokens, int count, int* pos, DsxExprNode** out
) {
    DsxExprNode* node;
    DsxStatus status;
    if (out == 0 || *pos >= count) return DSX_INVALID;
    node = _dsx_expr_new_node_copy(tokens[*pos]);
    if (node == 0) return DSX_NOMEM;
    (*pos)++;
    if (_dsx_expr_is_operator_token(node->token)) {
        status = _dsx_expr_prefix_build(tokens, count, pos, &node->left);
        if (status != DSX_OK) {
            dsx_expr_tree_destroy(node);
            return status;
        }
        status = _dsx_expr_prefix_build(tokens, count, pos, &node->right);
        if (status != DSX_OK) {
            dsx_expr_tree_destroy(node);
            return status;
        }
    }
    *out = node;
    return DSX_OK;
}

static inline DsxStatus dsx_expr_tree_from_prefix(
    const char* expr, DsxExprNode** out
) {
    char** tokens = 0;
    int count = 0, pos = 0;
    DsxStatus status;
    if (out == 0) return DSX_INVALID;
    *out = 0;
    status = _dsx_expr_tokenize(expr, &tokens, &count);
    if (status != DSX_OK) return status;
    status = _dsx_expr_prefix_build(tokens, count, &pos, out);
    if (status == DSX_OK && pos != count) {
        dsx_expr_tree_destroy(*out);
        *out = 0;
        status = DSX_INVALID;
    }
    _dsx_expr_free_tokens(tokens, count);
    return status;
}

static inline DsxStatus dsx_expr_tree_from_infix(
    const char* expr, DsxExprNode** out
) {
    char** tokens = 0;
    char** postfix = 0;
    int count = 0, post_count = 0;
    DsxStatus status;
    if (out == 0) return DSX_INVALID;
    *out = 0;
    status = _dsx_expr_tokenize(expr, &tokens, &count);
    if (status != DSX_OK) return status;
    status = _dsx_expr_to_postfix(tokens, count, &postfix, &post_count);
    if (status == DSX_OK)
        status = _dsx_expr_tree_from_suffix_tokens(postfix, post_count, out);
    _dsx_expr_free_tokens(tokens, count);
    _dsx_expr_free_tokens(postfix, post_count);
    return status;
}

static inline int _dsx_expr_parse_int(const char* s, int* out) {
    int i = 0, sign = 1, n = 0;
    if (s == 0 || out == 0) return 0;
    if (s[i] == '+' || s[i] == '-') sign = s[i++] == '-' ? -1 : 1;
    if (!_dsx_expr_is_digit(s[i])) return 0;
    while (_dsx_expr_is_digit(s[i])) n = n * 10 + s[i++] - '0';
    if (s[i] != '\0') return 0;
    *out = sign * n;
    return 1;
}

static inline int _dsx_expr_pow_int(int base, int exp, int* out) {
    int result = 1;
    if (exp < 0 || out == 0) return 0;
    while (exp-- > 0) result *= base;
    *out = result;
    return 1;
}

static inline DsxStatus dsx_expr_tree_eval_int(
    const DsxExprNode* root, int* out
) {
    int left, right;
    DsxStatus status;
    if (root == 0 || out == 0) return DSX_INVALID;
    if (!dsx_expr_node_is_operator(root)) {
        return _dsx_expr_parse_int(root->token, out) ? DSX_OK : DSX_INVALID;
    }
    status = dsx_expr_tree_eval_int(root->left, &left);
    if (status != DSX_OK) return status;
    status = dsx_expr_tree_eval_int(root->right, &right);
    if (status != DSX_OK) return status;
    if (root->token[0] == '+') *out = left + right;
    else if (root->token[0] == '-') *out = left - right;
    else if (root->token[0] == '*') *out = left * right;
    else if (root->token[0] == '/') {
        if (right == 0) return DSX_INVALID;
        *out = left / right;
    } else if (root->token[0] == '^') {
        if (!_dsx_expr_pow_int(left, right, out)) return DSX_INVALID;
    } else return DSX_INVALID;
    return DSX_OK;
}

static inline void _dsx_expr_tree_walk_from(
    const DsxExprNode* root,
    DsxExprWalkOrder order,
    DsxExprVisit visit,
    int depth,
    void* ctx
) {
    if (root == 0 || visit == 0) return;
    if (order == DSX_EXPR_PREORDER)
        visit(root, root->left, root->right, depth, ctx);
    _dsx_expr_tree_walk_from(root->left, order, visit, depth + 1, ctx);
    if (order == DSX_EXPR_INORDER)
        visit(root, root->left, root->right, depth, ctx);
    _dsx_expr_tree_walk_from(root->right, order, visit, depth + 1, ctx);
    if (order == DSX_EXPR_POSTORDER)
        visit(root, root->left, root->right, depth, ctx);
}

static inline void dsx_expr_tree_walk(
    const DsxExprNode* root,
    DsxExprWalkOrder order,
    DsxExprVisit visit,
    void* ctx
) {
    _dsx_expr_tree_walk_from(root, order, visit, 0, ctx);
}

#endif
