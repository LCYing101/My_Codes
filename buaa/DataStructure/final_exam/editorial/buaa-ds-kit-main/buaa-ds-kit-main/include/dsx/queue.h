#ifndef DSX_QUEUE_H
#define DSX_QUEUE_H

#include <stdlib.h>

#include "common.h"

#define DSX_DETAIL_QUEUE_PICK(_1, _2, _3, NAME, ...) NAME
#define DSX_DECLARE_QUEUE(...)                                                \
    DSX_DETAIL_QUEUE_PICK(                                                    \
        __VA_ARGS__, DSX_DECLARE_QUEUE_WITH_OPS, DSX_DECLARE_QUEUE_DEFAULT,   \
        _dsx_unused                                                           \
    )(__VA_ARGS__)

#define DSX_DECLARE_QUEUE_DEFAULT(Prefix, Type)                               \
    static inline void _##Prefix##_queue_default_ops(                         \
        DsxElementOp op, const Type* src, Type* dest                          \
    ) {                                                                       \
        Type zero = {0};                                                      \
        switch (op) {                                                         \
        case DSX_OP_DEFAULT_CONSTRUCT: *dest = zero; break;                   \
        case DSX_OP_COPY_CONSTRUCT:                                           \
        case DSX_OP_MOVE_CONSTRUCT:                                           \
        case DSX_OP_COPY_ASSIGN:                                              \
        case DSX_OP_MOVE_ASSIGN: *dest = *src; break;                         \
        case DSX_OP_DESTROY:                                                  \
            (void)src;                                                        \
            (void)dest;                                                       \
            break;                                                            \
        }                                                                     \
    }                                                                         \
    DSX_DECLARE_QUEUE_WITH_OPS(Prefix, Type, _##Prefix##_queue_default_ops)

#define DSX_DECLARE_QUEUE_WITH_OPS(Prefix, Type, ops)                         \
    typedef struct Prefix##_Queue {                                           \
        Type* data;                                                           \
        int size;                                                             \
        int capacity;                                                         \
        int front;                                                            \
    } Prefix##_Queue;                                                         \
                                                                              \
    static inline int _##Prefix##_queue_valid(Prefix##_Queue* queue) {        \
        return queue != 0 && queue->data != 0 && queue->capacity > 0          \
               && queue->size >= 0 && queue->size <= queue->capacity          \
               && queue->front >= 0 && queue->front < queue->capacity;        \
    }                                                                         \
                                                                              \
    static inline int _##Prefix##_queue_index(                                \
        Prefix##_Queue* queue, int offset                                     \
    ) {                                                                       \
        return (queue->front + offset) % queue->capacity;                     \
    }                                                                         \
                                                                              \
    static inline void _##Prefix##_queue_destroy_one(Type* value) {           \
        ops(DSX_OP_DESTROY, value, 0);                                        \
    }                                                                         \
                                                                              \
    static inline void _##Prefix##_queue_destroy_all(Prefix##_Queue* queue) { \
        int i;                                                                \
        for (i = 0; i < queue->size; i++)                                     \
            _##Prefix##_queue_destroy_one(                                    \
                &queue->data[_##Prefix##_queue_index(queue, i)]               \
            );                                                                \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_init(                                    \
        Prefix##_Queue* queue, int initial_capacity                           \
    ) {                                                                       \
        if (queue == 0 || initial_capacity < 0) return DSX_INVALID;           \
        if (initial_capacity == 0) initial_capacity = 1;                      \
        queue->data = (Type*)malloc(sizeof(Type) * (size_t)initial_capacity); \
        if (queue->data == 0) {                                               \
            queue->size = 0;                                                  \
            queue->capacity = 0;                                              \
            queue->front = 0;                                                 \
            return DSX_NOMEM;                                                 \
        }                                                                     \
        queue->size = 0;                                                      \
        queue->capacity = initial_capacity;                                   \
        queue->front = 0;                                                     \
        return DSX_OK;                                                        \
    }                                                                         \
                                                                              \
    static inline void Prefix##_destroy(Prefix##_Queue* queue) {              \
        if (queue == 0) return;                                               \
        if (queue->data != 0) _##Prefix##_queue_destroy_all(queue);           \
        free(queue->data);                                                    \
        queue->data = 0;                                                      \
        queue->size = 0;                                                      \
        queue->capacity = 0;                                                  \
        queue->front = 0;                                                     \
    }                                                                         \
                                                                              \
    static inline void Prefix##_clear(Prefix##_Queue* queue) {                \
        if (!_##Prefix##_queue_valid(queue)) return;                          \
        _##Prefix##_queue_destroy_all(queue);                                 \
        queue->size = 0;                                                      \
        queue->front = 0;                                                     \
    }                                                                         \
                                                                              \
    static inline int Prefix##_empty(Prefix##_Queue* queue) {                 \
        return queue == 0 || queue->size == 0;                                \
    }                                                                         \
                                                                              \
    static inline int Prefix##_size(Prefix##_Queue* queue) {                  \
        return queue == 0 ? 0 : queue->size;                                  \
    }                                                                         \
                                                                              \
    static inline int Prefix##_capacity(Prefix##_Queue* queue) {              \
        return queue == 0 ? 0 : queue->capacity;                              \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_reserve(                                 \
        Prefix##_Queue* queue, int capacity                                   \
    ) {                                                                       \
        Type* next;                                                           \
        int next_capacity;                                                    \
        int i;                                                                \
        if (!_##Prefix##_queue_valid(queue) || capacity < 0)                  \
            return DSX_INVALID;                                               \
        if (capacity <= queue->capacity) return DSX_OK;                       \
        next_capacity = queue->capacity > 0 ? queue->capacity : 1;            \
        while (next_capacity < capacity) next_capacity *= 2;                  \
        next = (Type*)malloc(sizeof(Type) * (size_t)next_capacity);           \
        if (next == 0) return DSX_NOMEM;                                      \
        for (i = 0; i < queue->size; i++)                                     \
            ops(DSX_OP_MOVE_CONSTRUCT,                                        \
                &queue->data[_##Prefix##_queue_index(queue, i)], &next[i]);   \
        _##Prefix##_queue_destroy_all(queue);                                 \
        free(queue->data);                                                    \
        queue->data = next;                                                   \
        queue->capacity = next_capacity;                                      \
        queue->front = 0;                                                     \
        return DSX_OK;                                                        \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_enqueue_copy(                            \
        Prefix##_Queue* queue, const Type* value                              \
    ) {                                                                       \
        DsxStatus status;                                                     \
        int index;                                                            \
        if (!_##Prefix##_queue_valid(queue) || value == 0)                    \
            return DSX_INVALID;                                               \
        status = Prefix##_reserve(queue, queue->size + 1);                    \
        if (status != DSX_OK) return status;                                  \
        index = _##Prefix##_queue_index(queue, queue->size);                  \
        ops(DSX_OP_COPY_CONSTRUCT, value, &queue->data[index]);               \
        queue->size++;                                                        \
        return DSX_OK;                                                        \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_enqueue_move(                            \
        Prefix##_Queue* queue, Type* value                                    \
    ) {                                                                       \
        DsxStatus status;                                                     \
        int index;                                                            \
        if (!_##Prefix##_queue_valid(queue) || value == 0)                    \
            return DSX_INVALID;                                               \
        status = Prefix##_reserve(queue, queue->size + 1);                    \
        if (status != DSX_OK) return status;                                  \
        index = _##Prefix##_queue_index(queue, queue->size);                  \
        ops(DSX_OP_MOVE_CONSTRUCT, value, &queue->data[index]);               \
        queue->size++;                                                        \
        return DSX_OK;                                                        \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_enqueue(                                 \
        Prefix##_Queue* queue, Type value                                     \
    ) {                                                                       \
        return Prefix##_enqueue_copy(queue, &value);                          \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_dequeue(Prefix##_Queue* queue, Type* out)\
    {                                                                         \
        int index;                                                            \
        if (!_##Prefix##_queue_valid(queue)) return DSX_INVALID;              \
        if (queue->size == 0) return DSX_EMPTY;                               \
        index = queue->front;                                                 \
        if (out != 0) ops(DSX_OP_MOVE_CONSTRUCT, &queue->data[index], out);   \
        _##Prefix##_queue_destroy_one(&queue->data[index]);                   \
        queue->size--;                                                        \
        queue->front = queue->size == 0 ? 0 : (queue->front + 1) % queue->capacity; \
        return DSX_OK;                                                        \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_peek(Prefix##_Queue* queue, Type* out) { \
        if (!_##Prefix##_queue_valid(queue) || out == 0)                      \
            return DSX_INVALID;                                               \
        if (queue->size == 0) return DSX_EMPTY;                               \
        ops(DSX_OP_COPY_CONSTRUCT, &queue->data[queue->front], out);          \
        return DSX_OK;                                                        \
    }

#endif
