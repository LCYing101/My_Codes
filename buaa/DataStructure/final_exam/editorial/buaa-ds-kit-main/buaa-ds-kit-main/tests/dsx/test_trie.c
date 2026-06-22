#include <stdio.h>

#include "../../include/dsx/trie.h"

static int failures = 0;

#define CHECK(expr)                                                 \
    do {                                                            \
        if (!(expr)) {                                              \
            printf("FAIL: %s:%d: %s\n", __FILE__, __LINE__, #expr); \
            failures++;                                             \
        }                                                           \
    } while (0)

static inline int lower_index(char c) {
    return c >= 'a' && c <= 'z' ? c - 'a' : -1;
}

DSX_DECLARE_TRIE(WordTrie, 26, lower_index)

int main(void) {
    WordTrie_Node* trie = WordTrie_create();
    WordTrie_Node* node = 0;

    CHECK(trie != 0);
    CHECK(WordTrie_child_count(trie) == 26);
    CHECK(WordTrie_insert(trie, "data") == DSX_OK);
    CHECK(WordTrie_insert(trie, "day") == DSX_OK);
    CHECK(WordTrie_search(trie, "data"));
    CHECK(WordTrie_search(trie, "day"));
    CHECK(WordTrie_starts_with(trie, "da"));
    CHECK(!WordTrie_search(trie, "date"));
    CHECK(WordTrie_walk(trie, "data", &node) == DSX_OK);
    CHECK(WordTrie_is_word(node));
    CHECK(WordTrie_child(trie, lower_index('d')) != 0);
    CHECK(WordTrie_walk(trie, "date", &node) == DSX_NOT_FOUND);
    CHECK(node == 0);
    CHECK(WordTrie_insert(trie, "DATA") == DSX_INVALID);
    CHECK(!WordTrie_search(trie, "DATA"));

    WordTrie_destroy(trie);
    WordTrie_destroy(0);

    return failures == 0 ? 0 : 1;
}
