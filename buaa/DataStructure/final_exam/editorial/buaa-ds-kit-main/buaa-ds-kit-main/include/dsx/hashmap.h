#ifndef DSX_HASHMAP_H
#define DSX_HASHMAP_H

#include <stdlib.h>
#include <string.h>

#include "common.h"

#define DSX_HASHMAP_EMPTY ((unsigned char)0x80)
#define DSX_HASHMAP_DELETED ((unsigned char)0xFE)

static inline unsigned int dsx_hash_cstr31(const char* str) {
    unsigned int h = 0;
    while (str != 0 && *str != '\0') {
        h = 31U * h + (unsigned char)*str;
        str++;
    }
    return h;
}

static inline unsigned int dsx_hash_cstr_shift5(const char* str) {
    unsigned int h = 0;
    while (str != 0 && *str != '\0') {
        h = (h << 5) + (unsigned char)*str;
        str++;
    }
    return h;
}

static inline unsigned int dsx_hash_int(int value) {
    if (value < 0) return (unsigned int)(-(value + 1)) + 1U;
    return (unsigned int)value;
}

static inline unsigned int dsx_hash_uint(unsigned int value) { return value; }

static inline unsigned int dsx_hash_string31(
    const char* str, unsigned int table_size
) {
    if (table_size == 0) return 0;
    return dsx_hash_cstr31(str) % table_size;
}

static inline unsigned int dsx_hash_string_shift5(
    const char* str, unsigned int table_size
) {
    if (table_size == 0) return 0;
    return dsx_hash_cstr_shift5(str) % table_size;
}

#define DSX_DETAIL_HASHMAP_PICK(_1, _2, _3, _4, _5, NAME, ...) NAME
#define DSX_DECLARE_HASHMAP(...)                                            \
    DSX_DETAIL_HASHMAP_PICK(                                                \
        __VA_ARGS__, DSX_DETAIL_DECLARE_HASHMAP_WITH_EQUAL,                 \
        DSX_DETAIL_DECLARE_HASHMAP_DEFAULT_EQUAL, _dsx_unused               \
    )(__VA_ARGS__)

#define DSX_DETAIL_DECLARE_HASHMAP_DEFAULT_EQUAL(Prefix, KeyType, ValueType, hash) \
    static inline int _##Prefix##_equal_default(KeyType a, KeyType b) {     \
        return a == b;                                                      \
    }                                                                       \
    DSX_DETAIL_DECLARE_HASHMAP_WITH_EQUAL(                                  \
        Prefix, KeyType, ValueType, hash, _##Prefix##_equal_default         \
    )

#define DSX_DETAIL_DECLARE_HASHMAP_WITH_EQUAL(                                \
    Prefix, KeyType, ValueType, hash, equal                                   \
)                                                                             \
    typedef struct Prefix##_Entry {                                           \
        KeyType key;                                                          \
        ValueType value;                                                      \
    } Prefix##_Entry;                                                         \
                                                                              \
    typedef struct Prefix##_Map {                                             \
        Prefix##_Entry* entries;                                              \
        unsigned char* ctrl;                                                  \
        unsigned int capacity;                                                \
        unsigned int size;                                                    \
        unsigned int deleted;                                                 \
    } Prefix##_Map;                                                           \
                                                                              \
    static inline unsigned int _##Prefix##_next_capacity(                     \
        unsigned int capacity                                                 \
    ) {                                                                       \
        unsigned int next = 8;                                                \
        while (next < capacity) next <<= 1;                                   \
        return next;                                                          \
    }                                                                         \
                                                                              \
    static inline unsigned char _##Prefix##_fingerprint(unsigned int h) {     \
        return (unsigned char)((h ^ (h >> 7) ^ (h >> 14)) & 0x7FU);           \
    }                                                                         \
                                                                              \
    static inline DsxStatus _##Prefix##_alloc(                                \
        Prefix##_Map* map, unsigned int capacity                              \
    ) {                                                                       \
        capacity = _##Prefix##_next_capacity(capacity);                       \
        map->entries = (Prefix##_Entry*)malloc(                               \
            sizeof(Prefix##_Entry) * (size_t)capacity                         \
        );                                                                    \
        if (map->entries == 0) return DSX_NOMEM;                              \
        map->ctrl = (unsigned char*)malloc(sizeof(unsigned char) * capacity); \
        if (map->ctrl == 0) {                                                 \
            free(map->entries);                                               \
            map->entries = 0;                                                 \
            return DSX_NOMEM;                                                 \
        }                                                                     \
        memset(map->ctrl, DSX_HASHMAP_EMPTY, capacity);                       \
        map->capacity = capacity;                                             \
        map->size = 0;                                                        \
        map->deleted = 0;                                                     \
        return DSX_OK;                                                        \
    }                                                                         \
                                                                              \
    static inline unsigned int _##Prefix##_find_slot(                         \
        Prefix##_Map* map, KeyType key, unsigned int h, int* found            \
    ) {                                                                       \
        unsigned int idx;                                                     \
        unsigned int first_deleted;                                           \
        unsigned int scanned;                                                 \
        unsigned int mask;                                                    \
        unsigned char fp;                                                     \
        unsigned char ctrl;                                                   \
        *found = 0;                                                           \
        mask = map->capacity - 1U;                                            \
        idx = h & mask;                                                       \
        first_deleted = map->capacity;                                        \
        fp = _##Prefix##_fingerprint(h);                                      \
        for (scanned = 0; scanned < map->capacity; scanned++) {               \
            ctrl = map->ctrl[idx];                                            \
            if (ctrl == DSX_HASHMAP_EMPTY)                                    \
                return first_deleted != map->capacity ? first_deleted : idx;  \
            if (ctrl == DSX_HASHMAP_DELETED) {                                \
                if (first_deleted == map->capacity) first_deleted = idx;      \
            } else if (ctrl == fp && equal(map->entries[idx].key, key)) {     \
                *found = 1;                                                   \
                return idx;                                                   \
            }                                                                 \
            idx = (idx + 1U) & mask;                                          \
        }                                                                     \
        return first_deleted;                                                 \
    }                                                                         \
                                                                              \
    static inline void _##Prefix##_insert_existing(                           \
        Prefix##_Map* map, Prefix##_Entry entry                               \
    ) {                                                                       \
        int found;                                                            \
        unsigned int h;                                                       \
        unsigned int idx;                                                     \
        h = hash(entry.key);                                                  \
        idx = _##Prefix##_find_slot(map, entry.key, h, &found);               \
        map->entries[idx] = entry;                                            \
        map->ctrl[idx] = _##Prefix##_fingerprint(h);                          \
        map->size++;                                                          \
    }                                                                         \
                                                                              \
    static inline DsxStatus _##Prefix##_rehash(                               \
        Prefix##_Map* map, unsigned int capacity                              \
    ) {                                                                       \
        Prefix##_Map next;                                                    \
        unsigned int i;                                                       \
        DsxStatus status;                                                     \
        status = _##Prefix##_alloc(&next, capacity);                          \
        if (status != DSX_OK) return status;                                  \
        for (i = 0; i < map->capacity; i++)                                   \
            if (map->ctrl[i] != DSX_HASHMAP_EMPTY                             \
                && map->ctrl[i] != DSX_HASHMAP_DELETED)                       \
                _##Prefix##_insert_existing(&next, map->entries[i]);          \
        free(map->entries);                                                   \
        free(map->ctrl);                                                      \
        *map = next;                                                          \
        return DSX_OK;                                                        \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_init(                                    \
        Prefix##_Map* map, unsigned int initial_capacity                      \
    ) {                                                                       \
        if (map == 0) return DSX_INVALID;                                     \
        return _##Prefix##_alloc(map, initial_capacity);                      \
    }                                                                         \
                                                                              \
    static inline void Prefix##_clear(Prefix##_Map* map) {                    \
        if (map == 0 || map->ctrl == 0) return;                               \
        memset(map->ctrl, DSX_HASHMAP_EMPTY, map->capacity);                  \
        map->size = 0;                                                        \
        map->deleted = 0;                                                     \
    }                                                                         \
                                                                              \
    static inline void Prefix##_destroy(Prefix##_Map* map) {                  \
        if (map == 0) return;                                                 \
        free(map->entries);                                                   \
        free(map->ctrl);                                                      \
        map->entries = 0;                                                     \
        map->ctrl = 0;                                                        \
        map->capacity = 0;                                                    \
        map->size = 0;                                                        \
        map->deleted = 0;                                                     \
    }                                                                         \
                                                                              \
    static inline DsxStatus _##Prefix##_grow_if_needed(Prefix##_Map* map) {   \
        unsigned int next;                                                    \
        if ((map->size + map->deleted + 1U) * 8U < map->capacity * 7U)        \
            return DSX_OK;                                                    \
        next = map->capacity == 0 ? 8U : map->capacity * 2U;                  \
        return _##Prefix##_rehash(map, next);                                 \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_put(                                     \
        Prefix##_Map* map, KeyType key, ValueType value                       \
    ) {                                                                       \
        int found;                                                            \
        unsigned int h;                                                       \
        unsigned int idx;                                                     \
        DsxStatus status;                                                     \
        if (map == 0 || map->entries == 0 || map->ctrl == 0)                  \
            return DSX_INVALID;                                               \
        status = _##Prefix##_grow_if_needed(map);                             \
        if (status != DSX_OK) return status;                                  \
        h = hash(key);                                                        \
        idx = _##Prefix##_find_slot(map, key, h, &found);                     \
        if (idx >= map->capacity) return DSX_NOMEM;                           \
        if (found) {                                                          \
            map->entries[idx].value = value;                                  \
            return DSX_OK;                                                    \
        }                                                                     \
        if (map->ctrl[idx] == DSX_HASHMAP_DELETED) map->deleted--;            \
        map->entries[idx].key = key;                                          \
        map->entries[idx].value = value;                                      \
        map->ctrl[idx] = _##Prefix##_fingerprint(h);                          \
        map->size++;                                                          \
        return DSX_OK;                                                        \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_insert(                                  \
        Prefix##_Map* map, KeyType key, ValueType value                       \
    ) {                                                                       \
        int found;                                                            \
        unsigned int h;                                                       \
        unsigned int idx;                                                     \
        DsxStatus status;                                                     \
        if (map == 0 || map->entries == 0 || map->ctrl == 0)                  \
            return DSX_INVALID;                                               \
        status = _##Prefix##_grow_if_needed(map);                             \
        if (status != DSX_OK) return status;                                  \
        h = hash(key);                                                        \
        idx = _##Prefix##_find_slot(map, key, h, &found);                     \
        if (idx >= map->capacity) return DSX_NOMEM;                           \
        if (found) return DSX_OK;                                             \
        if (map->ctrl[idx] == DSX_HASHMAP_DELETED) map->deleted--;            \
        map->entries[idx].key = key;                                          \
        map->entries[idx].value = value;                                      \
        map->ctrl[idx] = _##Prefix##_fingerprint(h);                          \
        map->size++;                                                          \
        return DSX_OK;                                                        \
    }                                                                         \
                                                                              \
    static inline ValueType* Prefix##_get(Prefix##_Map* map, KeyType key) {   \
        int found;                                                            \
        unsigned int idx;                                                     \
        if (map == 0 || map->entries == 0 || map->ctrl == 0                   \
            || map->capacity == 0)                                            \
            return 0;                                                         \
        idx = _##Prefix##_find_slot(map, key, hash(key), &found);             \
        return found ? &map->entries[idx].value : 0;                          \
    }                                                                         \
                                                                              \
    static inline int Prefix##_contains(Prefix##_Map* map, KeyType key) {     \
        return Prefix##_get(map, key) != 0;                                   \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_remove(Prefix##_Map* map, KeyType key) { \
        int found;                                                            \
        unsigned int idx;                                                     \
        if (map == 0 || map->entries == 0 || map->ctrl == 0                   \
            || map->capacity == 0)                                            \
            return DSX_INVALID;                                               \
        idx = _##Prefix##_find_slot(map, key, hash(key), &found);             \
        if (!found) return DSX_NOT_FOUND;                                     \
        map->ctrl[idx] = DSX_HASHMAP_DELETED;                                 \
        map->size--;                                                          \
        map->deleted++;                                                       \
        return DSX_OK;                                                        \
    }                                                                         \
                                                                              \
    static inline unsigned int Prefix##_size(Prefix##_Map* map) {             \
        return map == 0 ? 0 : map->size;                                      \
    }                                                                         \
                                                                              \
    static inline unsigned int Prefix##_capacity(Prefix##_Map* map) {         \
        return map == 0 ? 0 : map->capacity;                                  \
    }

#define DSX_DECLARE_HASHSET(Prefix, Type, hash) \
    DSX_DECLARE_HASHSET_DEFAULT_EQUAL(Prefix, Type, hash)

#define DSX_DECLARE_HASHSET_DEFAULT_EQUAL(Prefix, Type, hash)     \
    static inline int _##Prefix##_equal_default(Type a, Type b) { \
        return a == b;                                            \
    }                                                             \
    DSX_DECLARE_HASHSET_WITH_EQUAL(                               \
        Prefix, Type, hash, _##Prefix##_equal_default             \
    )

#define DSX_DECLARE_HASHSET_WITH_EQUAL(Prefix, Type, hash, equal)              \
    typedef struct Prefix##_Node {                                             \
        Type data;                                                             \
    } Prefix##_Node;                                                           \
                                                                               \
    typedef struct Prefix##_Table {                                            \
        Prefix##_Node* entries;                                                \
        unsigned char* ctrl;                                                   \
        unsigned int capacity;                                                 \
        unsigned int size;                                                     \
        unsigned int deleted;                                                  \
    } Prefix##_Table;                                                          \
                                                                               \
    static inline unsigned int _##Prefix##_next_capacity(                      \
        unsigned int capacity                                                  \
    ) {                                                                        \
        unsigned int next = 8;                                                 \
        while (next < capacity) next <<= 1;                                    \
        return next;                                                           \
    }                                                                          \
                                                                               \
    static inline unsigned char _##Prefix##_fingerprint(unsigned int h) {      \
        return (unsigned char)((h ^ (h >> 7) ^ (h >> 14)) & 0x7FU);            \
    }                                                                          \
                                                                               \
    static inline DsxStatus _##Prefix##_alloc(                                 \
        Prefix##_Table* table, unsigned int capacity                           \
    ) {                                                                        \
        capacity = _##Prefix##_next_capacity(capacity);                        \
        table->entries =                                                       \
            (Prefix##_Node*)malloc(sizeof(Prefix##_Node) * (size_t)capacity);  \
        if (table->entries == 0) return DSX_NOMEM;                             \
        table->ctrl =                                                          \
            (unsigned char*)malloc(sizeof(unsigned char) * capacity);          \
        if (table->ctrl == 0) {                                                \
            free(table->entries);                                              \
            table->entries = 0;                                                \
            return DSX_NOMEM;                                                  \
        }                                                                      \
        memset(table->ctrl, DSX_HASHMAP_EMPTY, capacity);                      \
        table->capacity = capacity;                                            \
        table->size = 0;                                                       \
        table->deleted = 0;                                                    \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline unsigned int _##Prefix##_find_slot(                          \
        Prefix##_Table* table, Type value, unsigned int h, int* found          \
    ) {                                                                        \
        unsigned int idx;                                                      \
        unsigned int first_deleted;                                            \
        unsigned int scanned;                                                  \
        unsigned int mask;                                                     \
        unsigned char fp;                                                      \
        unsigned char ctrl;                                                    \
        *found = 0;                                                            \
        mask = table->capacity - 1U;                                           \
        idx = h & mask;                                                        \
        first_deleted = table->capacity;                                       \
        fp = _##Prefix##_fingerprint(h);                                       \
        for (scanned = 0; scanned < table->capacity; scanned++) {              \
            ctrl = table->ctrl[idx];                                           \
            if (ctrl == DSX_HASHMAP_EMPTY)                                     \
                return first_deleted != table->capacity ? first_deleted : idx; \
            if (ctrl == DSX_HASHMAP_DELETED) {                                 \
                if (first_deleted == table->capacity) first_deleted = idx;     \
            } else if (ctrl == fp && equal(table->entries[idx].data, value)) { \
                *found = 1;                                                    \
                return idx;                                                    \
            }                                                                  \
            idx = (idx + 1U) & mask;                                           \
        }                                                                      \
        return first_deleted;                                                  \
    }                                                                          \
                                                                               \
    static inline void _##Prefix##_insert_existing(                            \
        Prefix##_Table* table, Prefix##_Node entry                             \
    ) {                                                                        \
        int found;                                                             \
        unsigned int h;                                                        \
        unsigned int idx;                                                      \
        h = hash(entry.data);                                                  \
        idx = _##Prefix##_find_slot(table, entry.data, h, &found);             \
        table->entries[idx] = entry;                                           \
        table->ctrl[idx] = _##Prefix##_fingerprint(h);                         \
        table->size++;                                                         \
    }                                                                          \
                                                                               \
    static inline DsxStatus _##Prefix##_rehash(                                \
        Prefix##_Table* table, unsigned int capacity                           \
    ) {                                                                        \
        Prefix##_Table next;                                                   \
        unsigned int i;                                                        \
        DsxStatus status;                                                      \
        status = _##Prefix##_alloc(&next, capacity);                           \
        if (status != DSX_OK) return status;                                   \
        for (i = 0; i < table->capacity; i++)                                  \
            if (table->ctrl[i] != DSX_HASHMAP_EMPTY                            \
                && table->ctrl[i] != DSX_HASHMAP_DELETED)                      \
                _##Prefix##_insert_existing(&next, table->entries[i]);         \
        free(table->entries);                                                  \
        free(table->ctrl);                                                     \
        *table = next;                                                         \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_init(                                     \
        Prefix##_Table* table, unsigned int initial_capacity                   \
    ) {                                                                        \
        if (table == 0) return DSX_INVALID;                                    \
        return _##Prefix##_alloc(table, initial_capacity);                     \
    }                                                                          \
                                                                               \
    static inline void Prefix##_clear(Prefix##_Table* table) {                 \
        if (table == 0 || table->ctrl == 0) return;                            \
        memset(table->ctrl, DSX_HASHMAP_EMPTY, table->capacity);               \
        table->size = 0;                                                       \
        table->deleted = 0;                                                    \
    }                                                                          \
                                                                               \
    static inline void Prefix##_destroy(Prefix##_Table* table) {               \
        if (table == 0) return;                                                \
        free(table->entries);                                                  \
        free(table->ctrl);                                                     \
        table->entries = 0;                                                    \
        table->ctrl = 0;                                                       \
        table->capacity = 0;                                                   \
        table->size = 0;                                                       \
        table->deleted = 0;                                                    \
    }                                                                          \
                                                                               \
    static inline DsxStatus _##Prefix##_grow_if_needed(                        \
        Prefix##_Table* table                                                  \
    ) {                                                                        \
        unsigned int next;                                                     \
        if ((table->size + table->deleted + 1U) * 8U < table->capacity * 7U)   \
            return DSX_OK;                                                     \
        next = table->capacity == 0 ? 8U : table->capacity * 2U;               \
        return _##Prefix##_rehash(table, next);                                \
    }                                                                          \
                                                                               \
    static inline Prefix##_Node* Prefix##_find(                                \
        Prefix##_Table* table, Type value                                      \
    ) {                                                                        \
        int found;                                                             \
        unsigned int idx;                                                      \
        if (table == 0 || table->entries == 0 || table->ctrl == 0              \
            || table->capacity == 0)                                           \
            return 0;                                                          \
        idx = _##Prefix##_find_slot(table, value, hash(value), &found);        \
        return found ? &table->entries[idx] : 0;                               \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_insert(                                   \
        Prefix##_Table* table, Type value                                      \
    ) {                                                                        \
        int found;                                                             \
        unsigned int h;                                                        \
        unsigned int idx;                                                      \
        DsxStatus status;                                                      \
        if (table == 0 || table->entries == 0 || table->ctrl == 0)             \
            return DSX_INVALID;                                                \
        status = _##Prefix##_grow_if_needed(table);                            \
        if (status != DSX_OK) return status;                                   \
        h = hash(value);                                                       \
        idx = _##Prefix##_find_slot(table, value, h, &found);                  \
        if (idx >= table->capacity) return DSX_NOMEM;                          \
        if (found) return DSX_OK;                                              \
        if (table->ctrl[idx] == DSX_HASHMAP_DELETED) table->deleted--;         \
        table->entries[idx].data = value;                                      \
        table->ctrl[idx] = _##Prefix##_fingerprint(h);                         \
        table->size++;                                                         \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_remove(                                   \
        Prefix##_Table* table, Type value                                      \
    ) {                                                                        \
        int found;                                                             \
        unsigned int idx;                                                      \
        if (table == 0 || table->entries == 0 || table->ctrl == 0              \
            || table->capacity == 0)                                           \
            return DSX_INVALID;                                                \
        idx = _##Prefix##_find_slot(table, value, hash(value), &found);        \
        if (!found) return DSX_NOT_FOUND;                                      \
        table->ctrl[idx] = DSX_HASHMAP_DELETED;                                \
        table->size--;                                                         \
        table->deleted++;                                                      \
        return DSX_OK;                                                         \
    }

#endif
