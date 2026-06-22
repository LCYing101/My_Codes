#ifndef DSX_TRIE_H
#define DSX_TRIE_H

#include <stdlib.h>

#include "common.h"

#define DSX_DECLARE_TRIE(Prefix, ALPHABET_SIZE, map_char)                      \
    typedef struct Prefix##_Node {                                             \
        char is_word;                                                          \
        struct Prefix##_Node** child;                                          \
        int child_count;                                                       \
    } Prefix##_Node;                                                           \
                                                                               \
    static inline Prefix##_Node* Prefix##_create(void) {                       \
        int i;                                                                 \
        Prefix##_Node* node = (Prefix##_Node*)malloc(sizeof(Prefix##_Node));   \
        if (node == 0) return 0;                                               \
        node->child = (Prefix##_Node**)malloc(                                 \
            sizeof(Prefix##_Node*) * (size_t)(ALPHABET_SIZE)                   \
        );                                                                     \
        if (node->child == 0) {                                                \
            free(node);                                                        \
            return 0;                                                          \
        }                                                                      \
        node->is_word = 0;                                                     \
        node->child_count = (ALPHABET_SIZE);                                   \
        for (i = 0; i < (ALPHABET_SIZE); i++) node->child[i] = 0;              \
        return node;                                                           \
    }                                                                          \
                                                                               \
    static inline void Prefix##_destroy(Prefix##_Node* root) {                 \
        int i;                                                                 \
        if (root == 0) return;                                                 \
        for (i = 0; i < root->child_count; i++)                                \
            Prefix##_destroy(root->child[i]);                                  \
        free(root->child);                                                     \
        free(root);                                                            \
    }                                                                          \
                                                                               \
    static inline Prefix##_Node* Prefix##_child(                               \
        Prefix##_Node* node, int index                                         \
    ) {                                                                        \
        if (node == 0 || index < 0 || index >= node->child_count) return 0;    \
        return node->child[index];                                             \
    }                                                                          \
                                                                               \
    static inline int Prefix##_child_count(Prefix##_Node* node) {              \
        return node == 0 ? 0 : node->child_count;                              \
    }                                                                          \
                                                                               \
    static inline int Prefix##_is_word(Prefix##_Node* node) {                  \
        return node != 0 && node->is_word != 0;                                \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_walk(                                     \
        Prefix##_Node* root, const char* text, Prefix##_Node** out             \
    ) {                                                                        \
        int idx;                                                               \
        if (root == 0 || text == 0 || out == 0) return DSX_INVALID;            \
        while (*text != '\0') {                                                \
            idx = map_char(*text);                                             \
            if (idx < 0 || idx >= root->child_count) return DSX_INVALID;       \
            root = root->child[idx];                                           \
            if (root == 0) {                                                   \
                *out = 0;                                                      \
                return DSX_NOT_FOUND;                                          \
            }                                                                  \
            text++;                                                            \
        }                                                                      \
        *out = root;                                                           \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_insert(                                   \
        Prefix##_Node* root, const char* word                                  \
    ) {                                                                        \
        int idx;                                                               \
        Prefix##_Node* next;                                                   \
        if (root == 0 || word == 0) return DSX_INVALID;                        \
        while (*word != '\0') {                                                \
            idx = map_char(*word);                                             \
            if (idx < 0 || idx >= root->child_count) return DSX_INVALID;       \
            if (root->child[idx] == 0) {                                       \
                next = Prefix##_create();                                      \
                if (next == 0) return DSX_NOMEM;                               \
                root->child[idx] = next;                                       \
            }                                                                  \
            root = root->child[idx];                                           \
            word++;                                                            \
        }                                                                      \
        root->is_word = 1;                                                     \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline int Prefix##_search(Prefix##_Node* root, const char* word) { \
        Prefix##_Node* node;                                                   \
        if (Prefix##_walk(root, word, &node) != DSX_OK) return 0;              \
        return Prefix##_is_word(node);                                         \
    }                                                                          \
                                                                               \
    static inline int Prefix##_starts_with(                                    \
        Prefix##_Node* root, const char* prefix                                \
    ) {                                                                        \
        Prefix##_Node* node;                                                   \
        return Prefix##_walk(root, prefix, &node) == DSX_OK;                   \
    }

#endif
