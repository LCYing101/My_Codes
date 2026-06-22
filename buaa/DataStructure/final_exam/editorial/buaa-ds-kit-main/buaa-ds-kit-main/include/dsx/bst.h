#ifndef DSX_BST_H
#define DSX_BST_H

#include <stdlib.h>

#include "common.h"

#define DSX_DETAIL_BST_PICK(_1, _2, _3, NAME, ...) NAME
#define DSX_DECLARE_BST(...)                                                 \
    DSX_DETAIL_BST_PICK(                                                     \
        __VA_ARGS__, DSX_DECLARE_BST_WITH_CMP, DSX_DECLARE_BST_DEFAULT,      \
        _dsx_unused                                                          \
    )(__VA_ARGS__)

#define DSX_DECLARE_BST_DEFAULT(Prefix, Type)                                \
    static inline int _##Prefix##_less_default(Type a, Type b) {             \
        return a < b;                                                        \
    }                                                                        \
    DSX_DECLARE_BST_WITH_CMP(Prefix, Type, _##Prefix##_less_default)

#define DSX_DECLARE_BST_WITH_CMP(Prefix, Type, cmp)                          \
    typedef struct Prefix##_Node {                                           \
        Type data;                                                           \
        struct Prefix##_Node* left;                                          \
        struct Prefix##_Node* right;                                         \
    } Prefix##_Node;                                                         \
                                                                             \
    static inline Prefix##_Node* _##Prefix##_new_node(Type value) {          \
        Prefix##_Node* node = (Prefix##_Node*)malloc(sizeof(Prefix##_Node)); \
        if (node == 0) return 0;                                             \
        node->data = value;                                                  \
        node->left = 0;                                                      \
        node->right = 0;                                                     \
        return node;                                                         \
    }                                                                        \
                                                                             \
    static inline DsxStatus Prefix##_insert(                                 \
        Prefix##_Node** root, Type value                                     \
    ) {                                                                      \
        Prefix##_Node* node;                                                 \
        if (root == 0) return DSX_INVALID;                                   \
        if (*root == 0) {                                                    \
            node = _##Prefix##_new_node(value);                              \
            if (node == 0) return DSX_NOMEM;                                 \
            *root = node;                                                    \
            return DSX_OK;                                                   \
        }                                                                    \
        if (cmp(value, (*root)->data))                                       \
            return Prefix##_insert(&(*root)->left, value);                   \
        if (cmp((*root)->data, value))                                       \
            return Prefix##_insert(&(*root)->right, value);                  \
        return DSX_OK;                                                       \
    }                                                                        \
                                                                             \
    static inline Prefix##_Node* Prefix##_search(                            \
        Prefix##_Node* root, Type value                                      \
    ) {                                                                      \
        while (root != 0) {                                                  \
            if (!cmp(value, root->data) && !cmp(root->data, value))          \
                return root;                                                 \
            if (cmp(value, root->data)) root = root->left;                   \
            else root = root->right;                                         \
        }                                                                    \
        return 0;                                                            \
    }                                                                        \
                                                                             \
    static inline Prefix##_Node* _##Prefix##_min_node(Prefix##_Node* root) { \
        while (root != 0 && root->left != 0) root = root->left;              \
        return root;                                                         \
    }                                                                        \
                                                                             \
    static inline DsxStatus Prefix##_remove(                                 \
        Prefix##_Node** root, Type value                                     \
    ) {                                                                      \
        Prefix##_Node* old;                                                  \
        Prefix##_Node* next;                                                 \
        if (root == 0 || *root == 0) return DSX_NOT_FOUND;                   \
        if (cmp(value, (*root)->data))                                       \
            return Prefix##_remove(&(*root)->left, value);                   \
        if (cmp((*root)->data, value))                                       \
            return Prefix##_remove(&(*root)->right, value);                  \
        old = *root;                                                         \
        if ((*root)->left == 0) {                                            \
            *root = (*root)->right;                                          \
            free(old);                                                       \
            return DSX_OK;                                                   \
        }                                                                    \
        if ((*root)->right == 0) {                                           \
            *root = (*root)->left;                                           \
            free(old);                                                       \
            return DSX_OK;                                                   \
        }                                                                    \
        next = _##Prefix##_min_node((*root)->right);                         \
        (*root)->data = next->data;                                          \
        return Prefix##_remove(&(*root)->right, next->data);                 \
    }                                                                        \
                                                                             \
    static inline void Prefix##_preorder(                                    \
        Prefix##_Node* root, void (*visit)(Type*, void*), void* ctx          \
    ) {                                                                      \
        if (root == 0) return;                                               \
        visit(&root->data, ctx);                                             \
        Prefix##_preorder(root->left, visit, ctx);                           \
        Prefix##_preorder(root->right, visit, ctx);                          \
    }                                                                        \
                                                                             \
    static inline void Prefix##_inorder(                                     \
        Prefix##_Node* root, void (*visit)(Type*, void*), void* ctx          \
    ) {                                                                      \
        if (root == 0) return;                                               \
        Prefix##_inorder(root->left, visit, ctx);                            \
        visit(&root->data, ctx);                                             \
        Prefix##_inorder(root->right, visit, ctx);                           \
    }                                                                        \
                                                                             \
    static inline void Prefix##_postorder(                                   \
        Prefix##_Node* root, void (*visit)(Type*, void*), void* ctx          \
    ) {                                                                      \
        if (root == 0) return;                                               \
        Prefix##_postorder(root->left, visit, ctx);                          \
        Prefix##_postorder(root->right, visit, ctx);                         \
        visit(&root->data, ctx);                                             \
    }                                                                        \
                                                                             \
    static inline void Prefix##_destroy(Prefix##_Node* root) {               \
        if (root == 0) return;                                               \
        Prefix##_destroy(root->left);                                        \
        Prefix##_destroy(root->right);                                       \
        free(root);                                                          \
    }

#endif
