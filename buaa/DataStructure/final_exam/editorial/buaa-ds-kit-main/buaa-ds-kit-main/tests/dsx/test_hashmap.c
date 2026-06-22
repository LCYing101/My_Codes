#include <stdio.h>

#include "../../include/dsx/hashmap.h"

static int failures = 0;

#define CHECK(expr)                                                 \
    do {                                                            \
        if (!(expr)) {                                              \
            printf("FAIL: %s:%d: %s\n", __FILE__, __LINE__, #expr); \
            failures++;                                             \
        }                                                           \
    } while (0)

static inline int int_equal(int a, int b) { return a == b; }

static inline unsigned int int_hash_value(int value) {
    return dsx_hash_int(value);
}

static inline unsigned int zero_hash(int value) {
    (void)value;
    return 0;
}

DSX_DECLARE_HASHMAP(IntMap, int, int, int_hash_value)
DSX_DECLARE_HASHMAP(IntMapEq, int, int, int_hash_value, int_equal)
DSX_DECLARE_HASHMAP(CollideMap, int, int, zero_hash)
DSX_DECLARE_HASHSET_WITH_EQUAL(IntSet, int, int_hash_value, int_equal)

int main(void) {
    IntMap_Map map;
    IntMapEq_Map map_eq;
    CollideMap_Map collisions;
    IntSet_Table set;
    int i;
    int* found_value;

    CHECK(IntMap_init(&map, 2) == DSX_OK);
    CHECK(IntMap_put(&map, 7, 70) == DSX_OK);
    CHECK(IntMap_get(&map, 7) != 0);
    CHECK(*IntMap_get(&map, 7) == 70);
    CHECK(IntMap_put(&map, 7, 700) == DSX_OK);
    CHECK(*IntMap_get(&map, 7) == 700);
    CHECK(IntMap_insert(&map, 7, 701) == DSX_OK);
    CHECK(*IntMap_get(&map, 7) == 700);
    CHECK(IntMap_contains(&map, 7));
    CHECK(IntMap_remove(&map, 7) == DSX_OK);
    CHECK(!IntMap_contains(&map, 7));
    CHECK(IntMap_remove(&map, 7) == DSX_NOT_FOUND);
    IntMap_destroy(&map);

    CHECK(IntMapEq_init(&map_eq, 0) == DSX_OK);
    CHECK(IntMapEq_put(&map_eq, -3, 9) == DSX_OK);
    CHECK(IntMapEq_contains(&map_eq, -3));
    IntMapEq_destroy(&map_eq);

    CHECK(CollideMap_init(&collisions, 1) == DSX_OK);
    for (i = 0; i < 40; i++)
        CHECK(CollideMap_put(&collisions, i, i * 10) == DSX_OK);
    for (i = 0; i < 40; i++) {
        found_value = CollideMap_get(&collisions, i);
        CHECK(found_value != 0);
        if (found_value != 0) CHECK(*found_value == i * 10);
    }
    for (i = 0; i < 20; i++)
        CHECK(CollideMap_remove(&collisions, i) == DSX_OK);
    for (i = 40; i < 60; i++)
        CHECK(CollideMap_put(&collisions, i, i * 10) == DSX_OK);
    CHECK(CollideMap_size(&collisions) == 40);
    CollideMap_destroy(&collisions);

    CHECK(IntSet_init(&set, 4) == DSX_OK);
    CHECK(IntSet_insert(&set, 10) == DSX_OK);
    CHECK(IntSet_insert(&set, 10) == DSX_OK);
    CHECK(set.size == 1);
    CHECK(IntSet_find(&set, 10) != 0);
    CHECK(IntSet_remove(&set, 10) == DSX_OK);
    CHECK(IntSet_find(&set, 10) == 0);
    IntSet_destroy(&set);

    CHECK(
        dsx_hash_string31("abc", 101)
        == ((unsigned int)('a' * 31U * 31U + 'b' * 31U + 'c') % 101U)
    );
    CHECK(
        dsx_hash_string_shift5("abc", 101)
        == ((unsigned int)((('a' << 5) + 'b') << 5) + 'c') % 101U
    );

    return failures == 0 ? 0 : 1;
}
