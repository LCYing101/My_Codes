#ifndef DSX_AVL_H
#define DSX_AVL_H

#include <stdlib.h>

#include "common.h"

#define DSX_DETAIL_AVL_PICK(_1, _2, _3, NAME, ...) NAME
#define DSX_DECLARE_AVL(...)                                                  \
    DSX_DETAIL_AVL_PICK(                                                      \
        __VA_ARGS__, DSX_DECLARE_AVL_WITH_CMP, DSX_DECLARE_AVL_DEFAULT,       \
        _dsx_unused                                                           \
    )(__VA_ARGS__)

#define DSX_DECLARE_AVL_DEFAULT(Prefix, Type)                                 \
    static inline int _##Prefix##_less_default(Type a, Type b) {              \
        return a < b;                                                         \
    }                                                                         \
    DSX_DECLARE_AVL_WITH_CMP(Prefix, Type, _##Prefix##_less_default)

#define DSX_DECLARE_AVL_WITH_CMP(Prefix, Type, cmp)                           \
    typedef struct Prefix##_Node {                                            \
        Type data;                                                            \
        int height;                                                           \
        struct Prefix##_Node* left;                                           \
        struct Prefix##_Node* right;                                          \
    } Prefix##_Node;                                                          \
                                                                              \
    static inline int _##Prefix##_height(Prefix##_Node* node) {               \
        return node == 0 ? 0 : node->height;                                  \
    }                                                                         \
                                                                              \
    static inline int _##Prefix##_max_int(int a, int b) {                     \
        return a > b ? a : b;                                                 \
    }                                                                         \
                                                                              \
    static inline void _##Prefix##_update(Prefix##_Node* node) {              \
        if (node != 0)                                                        \
            node->height = _##Prefix##_max_int(                               \
                               _##Prefix##_height(node->left),                \
                               _##Prefix##_height(node->right)                \
                           )                                                  \
                           + 1;                                               \
    }                                                                         \
                                                                              \
    static inline Prefix##_Node* _##Prefix##_new_node(Type value) {           \
        Prefix##_Node* node = (Prefix##_Node*)malloc(sizeof(Prefix##_Node));  \
        if (node == 0) return 0;                                              \
        node->data = value;                                                   \
        node->height = 1;                                                     \
        node->left = 0;                                                       \
        node->right = 0;                                                      \
        return node;                                                          \
    }                                                                         \
                                                                              \
    static inline Prefix##_Node* _##Prefix##_rotate_right(Prefix##_Node* y) { \
        Prefix##_Node* x = y->left;                                           \
        Prefix##_Node* t2 = x->right;                                         \
        x->right = y;                                                         \
        y->left = t2;                                                         \
        _##Prefix##_update(y);                                                \
        _##Prefix##_update(x);                                                \
        return x;                                                             \
    }                                                                         \
                                                                              \
    static inline Prefix##_Node* _##Prefix##_rotate_left(Prefix##_Node* x) {  \
        Prefix##_Node* y = x->right;                                          \
        Prefix##_Node* t2 = y->left;                                          \
        y->left = x;                                                          \
        x->right = t2;                                                        \
        _##Prefix##_update(x);                                                \
        _##Prefix##_update(y);                                                \
        return y;                                                             \
    }                                                                         \
                                                                              \
    static inline int _##Prefix##_balance(Prefix##_Node* node) {              \
        return node == 0 ? 0                                                  \
                         : _##Prefix##_height(node->left)                     \
                               - _##Prefix##_height(node->right);             \
    }                                                                         \
                                                                              \
    static inline Prefix##_Node* _##Prefix##_rebalance(Prefix##_Node* node) { \
        int balance;                                                          \
        if (node == 0) return 0;                                              \
        _##Prefix##_update(node);                                             \
        balance = _##Prefix##_balance(node);                                  \
        if (balance > 1) {                                                    \
            if (_##Prefix##_balance(node->left) < 0)                          \
                node->left = _##Prefix##_rotate_left(node->left);             \
            return _##Prefix##_rotate_right(node);                            \
        }                                                                     \
        if (balance < -1) {                                                   \
            if (_##Prefix##_balance(node->right) > 0)                         \
                node->right = _##Prefix##_rotate_right(node->right);          \
            return _##Prefix##_rotate_left(node);                             \
        }                                                                     \
        return node;                                                          \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_insert(                                  \
        Prefix##_Node** root, Type value                                      \
    ) {                                                                       \
        DsxStatus status;                                                     \
        if (root == 0) return DSX_INVALID;                                    \
        if (*root == 0) {                                                     \
            *root = _##Prefix##_new_node(value);                              \
            return *root == 0 ? DSX_NOMEM : DSX_OK;                           \
        }                                                                     \
        if (cmp(value, (*root)->data))                                        \
            status = Prefix##_insert(&(*root)->left, value);                  \
        else if (cmp((*root)->data, value))                                   \
            status = Prefix##_insert(&(*root)->right, value);                 \
        else return DSX_OK;                                                   \
        if (status != DSX_OK) return status;                                  \
        *root = _##Prefix##_rebalance(*root);                                 \
        return DSX_OK;                                                        \
    }                                                                         \
                                                                              \
    static inline Prefix##_Node* Prefix##_search(                             \
        Prefix##_Node* root, Type value                                       \
    ) {                                                                       \
        while (root != 0) {                                                   \
            if (!cmp(value, root->data) && !cmp(root->data, value))           \
                return root;                                                  \
            if (cmp(value, root->data)) root = root->left;                    \
            else root = root->right;                                          \
        }                                                                     \
        return 0;                                                             \
    }                                                                         \
                                                                              \
    static inline Prefix##_Node* _##Prefix##_min_node(Prefix##_Node* root) {  \
        while (root != 0 && root->left != 0) root = root->left;               \
        return root;                                                          \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_remove(                                  \
        Prefix##_Node** root, Type value                                      \
    ) {                                                                       \
        Prefix##_Node* old;                                                   \
        Prefix##_Node* next;                                                  \
        DsxStatus status;                                                     \
        if (root == 0 || *root == 0) return DSX_NOT_FOUND;                    \
        if (cmp(value, (*root)->data))                                        \
            status = Prefix##_remove(&(*root)->left, value);                  \
        else if (cmp((*root)->data, value))                                   \
            status = Prefix##_remove(&(*root)->right, value);                 \
        else {                                                                \
            old = *root;                                                      \
            if ((*root)->left == 0 || (*root)->right == 0) {                  \
                *root = (*root)->left != 0 ? (*root)->left : (*root)->right;  \
                free(old);                                                    \
                return DSX_OK;                                                \
            }                                                                 \
            next = _##Prefix##_min_node((*root)->right);                      \
            (*root)->data = next->data;                                       \
            status = Prefix##_remove(&(*root)->right, next->data);            \
        }                                                                     \
        if (status != DSX_OK) return status;                                  \
        *root = _##Prefix##_rebalance(*root);                                 \
        return DSX_OK;                                                        \
    }                                                                         \
                                                                              \
    static inline void Prefix##_inorder(                                      \
        Prefix##_Node* root, void (*visit)(Type*, void*), void* ctx           \
    ) {                                                                       \
        if (root == 0) return;                                                \
        Prefix##_inorder(root->left, visit, ctx);                             \
        visit(&root->data, ctx);                                              \
        Prefix##_inorder(root->right, visit, ctx);                            \
    }                                                                         \
                                                                              \
    static inline void Prefix##_preorder(                                     \
        Prefix##_Node* root, void (*visit)(Type*, void*), void* ctx           \
    ) {                                                                       \
        if (root == 0) return;                                                \
        visit(&root->data, ctx);                                              \
        Prefix##_preorder(root->left, visit, ctx);                            \
        Prefix##_preorder(root->right, visit, ctx);                           \
    }                                                                         \
                                                                              \
    static inline void Prefix##_postorder(                                    \
        Prefix##_Node* root, void (*visit)(Type*, void*), void* ctx           \
    ) {                                                                       \
        if (root == 0) return;                                                \
        Prefix##_postorder(root->left, visit, ctx);                           \
        Prefix##_postorder(root->right, visit, ctx);                          \
        visit(&root->data, ctx);                                              \
    }                                                                         \
                                                                              \
    static inline void Prefix##_destroy(Prefix##_Node* root) {                \
        if (root == 0) return;                                                \
        Prefix##_destroy(root->left);                                         \
        Prefix##_destroy(root->right);                                        \
        free(root);                                                           \
    }

#endif
