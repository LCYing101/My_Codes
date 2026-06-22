#ifndef DSX_PQUEUE_H
#define DSX_PQUEUE_H

#include <stdlib.h>

#include "common.h"

#define DSX_DETAIL_PQUEUE_PICK(_1, _2, _3, NAME, ...) NAME
#define DSX_DECLARE_PQUEUE(...)                                                \
    DSX_DETAIL_PQUEUE_PICK(                                                    \
        __VA_ARGS__, DSX_DECLARE_PQUEUE_WITH_CMP,                              \
        DSX_DECLARE_PQUEUE_DEFAULT, _dsx_unused                                \
    )(__VA_ARGS__)

#define DSX_DECLARE_PQUEUE_DEFAULT(Prefix, Type)                               \
    static inline int _##Prefix##_less_default(Type a, Type b) {               \
        return a < b;                                                          \
    }                                                                          \
    DSX_DECLARE_PQUEUE_WITH_CMP(Prefix, Type, _##Prefix##_less_default)

#define DSX_DECLARE_PQUEUE_WITH_CMP(Prefix, Type, cmp)                         \
    typedef struct Prefix##_PQueue {                                           \
        Type* data;                                                            \
        int size;                                                              \
        int capacity;                                                          \
    } Prefix##_PQueue;                                                         \
                                                                               \
    static inline DsxStatus Prefix##_init(                                     \
        Prefix##_PQueue* queue, int capacity                                   \
    ) {                                                                        \
        if (queue == 0 || capacity <= 0) return DSX_INVALID;                   \
        queue->data = (Type*)malloc(sizeof(Type) * (size_t)capacity);          \
        if (queue->data == 0) {                                                \
            queue->size = 0;                                                   \
            queue->capacity = 0;                                               \
            return DSX_NOMEM;                                                  \
        }                                                                      \
        queue->size = 0;                                                       \
        queue->capacity = capacity;                                            \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline void Prefix##_destroy(Prefix##_PQueue* queue) {              \
        if (queue == 0) return;                                                \
        free(queue->data);                                                     \
        queue->data = 0;                                                       \
        queue->size = 0;                                                       \
        queue->capacity = 0;                                                   \
    }                                                                          \
                                                                               \
    static inline void Prefix##_clear(Prefix##_PQueue* queue) {                \
        if (queue == 0) return;                                                \
        queue->size = 0;                                                       \
    }                                                                          \
                                                                               \
    static inline int Prefix##_empty(Prefix##_PQueue* queue) {                 \
        return queue == 0 || queue->size == 0;                                 \
    }                                                                          \
                                                                               \
    static inline int Prefix##_full(Prefix##_PQueue* queue) {                  \
        return queue != 0 && queue->size >= queue->capacity;                   \
    }                                                                          \
                                                                               \
    static inline int Prefix##_size(Prefix##_PQueue* queue) {                  \
        return queue == 0 ? 0 : queue->size;                                   \
    }                                                                          \
                                                                               \
    static inline int Prefix##_capacity(Prefix##_PQueue* queue) {              \
        return queue == 0 ? 0 : queue->capacity;                               \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_push(                                     \
        Prefix##_PQueue* queue, Type value                                     \
    ) {                                                                        \
        int i;                                                                 \
        int parent;                                                            \
        if (queue == 0 || queue->data == 0 || queue->capacity <= 0)            \
            return DSX_INVALID;                                                \
        if (Prefix##_full(queue)) return DSX_FULL;                             \
        i = queue->size++;                                                     \
        queue->data[i] = value;                                                \
        while (i > 0) {                                                        \
            parent = (i - 1) / 2;                                              \
            if (!cmp(queue->data[i], queue->data[parent])) break;              \
            DSX_SWAP(Type, queue->data[i], queue->data[parent]);               \
            i = parent;                                                        \
        }                                                                      \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline void _##Prefix##_sift_down(Prefix##_PQueue* queue, int i) {  \
        int child;                                                             \
        Type tmp = queue->data[i];                                             \
        child = 2 * i + 1;                                                     \
        while (child < queue->size) {                                          \
            if (child + 1 < queue->size                                        \
                && cmp(queue->data[child + 1], queue->data[child]))            \
                child++;                                                       \
            if (cmp(queue->data[child], tmp)) {                                \
                queue->data[(child - 1) / 2] = queue->data[child];             \
                child = 2 * child + 1;                                         \
            } else break;                                                      \
        }                                                                      \
        queue->data[(child - 1) / 2] = tmp;                                    \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_pop(Prefix##_PQueue* queue, Type* out) {  \
        if (queue == 0 || queue->data == 0 || out == 0) return DSX_INVALID;    \
        if (Prefix##_empty(queue)) return DSX_EMPTY;                           \
        *out = queue->data[0];                                                 \
        queue->data[0] = queue->data[--queue->size];                           \
        if (queue->size > 0) _##Prefix##_sift_down(queue, 0);                  \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_peek(Prefix##_PQueue* queue, Type* out) { \
        if (queue == 0 || queue->data == 0 || out == 0) return DSX_INVALID;    \
        if (Prefix##_empty(queue)) return DSX_EMPTY;                           \
        *out = queue->data[0];                                                 \
        return DSX_OK;                                                         \
    }

#endif
