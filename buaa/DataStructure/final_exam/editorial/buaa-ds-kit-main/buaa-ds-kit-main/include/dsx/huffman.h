#ifndef DSX_HUFFMAN_H
#define DSX_HUFFMAN_H

#include <stdlib.h>

#include "common.h"

#define DSX_DETAIL_HUFFMAN_PICK(_1, _2, _3, NAME, ...) NAME
#define DSX_DECLARE_HUFFMAN(...)                                              \
    DSX_DETAIL_HUFFMAN_PICK(                                                  \
        __VA_ARGS__, DSX_DECLARE_HUFFMAN_WITH_CMP,                            \
        DSX_DECLARE_HUFFMAN_DEFAULT, _dsx_unused                              \
    )(__VA_ARGS__)

#define DSX_DECLARE_HUFFMAN_DEFAULT(Prefix, WeightType)                       \
    static inline int _##Prefix##_less_default(WeightType a, WeightType b) {  \
        return a < b;                                                         \
    }                                                                         \
    DSX_DECLARE_HUFFMAN_WITH_CMP(Prefix, WeightType, _##Prefix##_less_default)

#define DSX_DECLARE_HUFFMAN_WITH_CMP(Prefix, WeightType, cmp)                 \
    typedef struct Prefix##_Node {                                            \
        WeightType weight;                                                    \
        struct Prefix##_Node* left;                                           \
        struct Prefix##_Node* right;                                          \
    } Prefix##_Node;                                                          \
                                                                              \
    static inline Prefix##_Node* _##Prefix##_new_node(                        \
        WeightType weight, Prefix##_Node* left, Prefix##_Node* right          \
    ) {                                                                       \
        Prefix##_Node* node = (Prefix##_Node*)malloc(sizeof(Prefix##_Node));  \
        if (node == 0) return 0;                                              \
        node->weight = weight;                                                \
        node->left = left;                                                    \
        node->right = right;                                                  \
        return node;                                                          \
    }                                                                         \
                                                                              \
    static inline void Prefix##_destroy(Prefix##_Node* root) {                \
        if (root == 0) return;                                                \
        Prefix##_destroy(root->left);                                         \
        Prefix##_destroy(root->right);                                        \
        free(root);                                                           \
    }                                                                         \
                                                                              \
    static inline Prefix##_Node* Prefix##_build(                              \
        const WeightType weights[], int n                                     \
    ) {                                                                       \
        Prefix##_Node** forest;                                               \
        Prefix##_Node* parent;                                                \
        int size;                                                             \
        int i;                                                                \
        int a;                                                                \
        int b;                                                                \
        if (weights == 0 || n <= 0) return 0;                                 \
        forest = (Prefix##_Node**)malloc(sizeof(Prefix##_Node*) * (size_t)n); \
        if (forest == 0) return 0;                                            \
        for (i = 0; i < n; i++) {                                             \
            forest[i] = _##Prefix##_new_node(weights[i], 0, 0);               \
            if (forest[i] == 0) {                                             \
                while (i-- > 0) Prefix##_destroy(forest[i]);                  \
                free(forest);                                                 \
                return 0;                                                     \
            }                                                                 \
        }                                                                     \
        size = n;                                                             \
        while (size > 1) {                                                    \
            a = 0;                                                            \
            b = 1;                                                            \
            if (cmp(forest[b]->weight, forest[a]->weight)) {                  \
                int t = a;                                                    \
                a = b;                                                        \
                b = t;                                                        \
            }                                                                 \
            for (i = 2; i < size; i++) {                                      \
                if (cmp(forest[i]->weight, forest[a]->weight)) {              \
                    b = a;                                                    \
                    a = i;                                                    \
                } else if (cmp(forest[i]->weight, forest[b]->weight)) b = i;  \
            }                                                                 \
            parent = _##Prefix##_new_node(                                    \
                forest[a]->weight + forest[b]->weight, forest[a], forest[b]   \
            );                                                                \
            if (parent == 0) {                                                \
                for (i = 0; i < size; i++) Prefix##_destroy(forest[i]);       \
                free(forest);                                                 \
                return 0;                                                     \
            }                                                                 \
            if (a > b) {                                                      \
                int t = a;                                                    \
                a = b;                                                        \
                b = t;                                                        \
            }                                                                 \
            forest[a] = parent;                                               \
            forest[b] = forest[size - 1];                                     \
            size--;                                                           \
        }                                                                     \
        parent = forest[0];                                                   \
        free(forest);                                                         \
        return parent;                                                        \
    }                                                                         \
                                                                              \
    static inline WeightType _##Prefix##_wpl_from(                            \
        Prefix##_Node* root, int depth                                        \
    ) {                                                                       \
        if (root == 0) return (WeightType)0;                                  \
        if (root->left == 0 && root->right == 0) return root->weight * depth; \
        return _##Prefix##_wpl_from(root->left, depth + 1)                    \
               + _##Prefix##_wpl_from(root->right, depth + 1);                \
    }                                                                         \
                                                                              \
    static inline WeightType Prefix##_weighted_path_length(                   \
        Prefix##_Node* root                                                   \
    ) {                                                                       \
        return _##Prefix##_wpl_from(root, 0);                                 \
    }

#endif
