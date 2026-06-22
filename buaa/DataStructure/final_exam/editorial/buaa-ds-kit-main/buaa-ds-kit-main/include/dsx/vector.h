#ifndef DSX_VECTOR_H
#define DSX_VECTOR_H

#include <stdlib.h>
#include <string.h>

#include "common.h"

#define DSX_DETAIL_VECTOR_PICK(_1, _2, _3, NAME, ...) NAME
#define DSX_DECLARE_VECTOR(...)                                                                                \
    DSX_DETAIL_VECTOR_PICK(__VA_ARGS__, DSX_DECLARE_VECTOR_WITH_OPS, DSX_DECLARE_VECTOR_DEFAULT, _dsx_unused)( \
        __VA_ARGS__                                                                                            \
    )

#define DSX_DECLARE_VECTOR_DEFAULT(Prefix, Type)         \
    static inline void _##Prefix##_vector_default_ops(   \
        DsxVectorOp op, const Type* src, Type* dest      \
    ) {                                                  \
        Type zero = {0};                                 \
        switch (op) {                                    \
        case OPS_DEFAULT_CONSTRUCT: *dest = zero; break; \
        case OPS_COPY_CONSTRUCT:                         \
        case OPS_MOVE_CONSTRUCT:                         \
        case OPS_COPY_ASSIGN:                            \
        case OPS_MOVE_ASSIGN: *dest = *src; break;       \
        case OPS_DESTROY:                                \
            (void)src;                                   \
            (void)dest;                                  \
            break;                                       \
        }                                                \
    }                                                    \
    DSX_DECLARE_VECTOR_WITH_OPS(Prefix, Type, _##Prefix##_vector_default_ops)

#define DSX_DECLARE_VECTOR_WITH_OPS(Prefix, Type, ops)                         \
    typedef struct Prefix##_Vector {                                           \
        Type* data;                                                            \
        int size;                                                              \
        int capacity;                                                          \
    } Prefix##_Vector;                                                         \
                                                                               \
    static inline int _##Prefix##_valid(Prefix##_Vector* vec) {                \
        return vec != 0 && vec->data != 0 && vec->capacity > 0                 \
               && vec->size >= 0 && vec->size <= vec->capacity;                \
    }                                                                          \
                                                                               \
    static inline void _##Prefix##_destroy_one(Type* value) {                  \
        ops(OPS_DESTROY, value, 0);                                            \
    }                                                                          \
                                                                               \
    static inline void _##Prefix##_destroy_range(                              \
        Prefix##_Vector* vec, int first, int last                              \
    ) {                                                                        \
        int i;                                                                 \
        for (i = first; i < last; i++) _##Prefix##_destroy_one(&vec->data[i]); \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_init(                                     \
        Prefix##_Vector* vec, int initial_capacity                             \
    ) {                                                                        \
        if (vec == 0 || initial_capacity < 0) return DSX_INVALID;              \
        if (initial_capacity == 0) initial_capacity = 1;                       \
        vec->data = (Type*)malloc(sizeof(Type) * (size_t)initial_capacity);    \
        if (vec->data == 0) {                                                  \
            vec->size = 0;                                                     \
            vec->capacity = 0;                                                 \
            return DSX_NOMEM;                                                  \
        }                                                                      \
        vec->size = 0;                                                         \
        vec->capacity = initial_capacity;                                      \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline void Prefix##_destroy(Prefix##_Vector* vec) {                \
        if (vec == 0) return;                                                  \
        if (vec->data != 0) _##Prefix##_destroy_range(vec, 0, vec->size);      \
        free(vec->data);                                                       \
        vec->data = 0;                                                         \
        vec->size = 0;                                                         \
        vec->capacity = 0;                                                     \
    }                                                                          \
                                                                               \
    static inline void Prefix##_clear(Prefix##_Vector* vec) {                  \
        if (!_##Prefix##_valid(vec)) return;                                   \
        _##Prefix##_destroy_range(vec, 0, vec->size);                          \
        vec->size = 0;                                                         \
    }                                                                          \
                                                                               \
    static inline int Prefix##_size(Prefix##_Vector* vec) {                    \
        return vec == 0 ? 0 : vec->size;                                       \
    }                                                                          \
                                                                               \
    static inline int Prefix##_capacity(Prefix##_Vector* vec) {                \
        return vec == 0 ? 0 : vec->capacity;                                   \
    }                                                                          \
                                                                               \
    static inline int Prefix##_empty(Prefix##_Vector* vec) {                   \
        return vec == 0 || vec->size == 0;                                     \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_reserve(                                  \
        Prefix##_Vector* vec, int capacity                                     \
    ) {                                                                        \
        Type* next;                                                            \
        int next_capacity;                                                     \
        int i;                                                                 \
        if (!_##Prefix##_valid(vec) || capacity < 0) return DSX_INVALID;       \
        if (capacity <= vec->capacity) return DSX_OK;                          \
        next_capacity = vec->capacity > 0 ? vec->capacity : 1;                 \
        while (next_capacity < capacity) next_capacity *= 2;                   \
        next = (Type*)malloc(sizeof(Type) * (size_t)next_capacity);            \
        if (next == 0) return DSX_NOMEM;                                       \
        for (i = 0; i < vec->size; i++)                                        \
            ops(OPS_MOVE_CONSTRUCT, &vec->data[i], &next[i]);                  \
        _##Prefix##_destroy_range(vec, 0, vec->size);                          \
        free(vec->data);                                                       \
        vec->data = next;                                                      \
        vec->capacity = next_capacity;                                         \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_resize(Prefix##_Vector* vec, int size) {  \
        int i;                                                                 \
        DsxStatus status;                                                      \
        if (!_##Prefix##_valid(vec) || size < 0) return DSX_INVALID;           \
        if (size < vec->size) {                                                \
            _##Prefix##_destroy_range(vec, size, vec->size);                   \
            vec->size = size;                                                  \
            return DSX_OK;                                                     \
        }                                                                      \
        status = Prefix##_reserve(vec, size);                                  \
        if (status != DSX_OK) return status;                                   \
        for (i = vec->size; i < size; i++)                                     \
            ops(OPS_DEFAULT_CONSTRUCT, 0, &vec->data[i]);                      \
        vec->size = size;                                                      \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_push_back_copy(                           \
        Prefix##_Vector* vec, const Type* value                                \
    ) {                                                                        \
        DsxStatus status;                                                      \
        if (!_##Prefix##_valid(vec) || value == 0) return DSX_INVALID;         \
        status = Prefix##_reserve(vec, vec->size + 1);                         \
        if (status != DSX_OK) return status;                                   \
        ops(OPS_COPY_CONSTRUCT, value, &vec->data[vec->size]);                 \
        vec->size++;                                                           \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_push_back_move(                           \
        Prefix##_Vector* vec, Type* value                                      \
    ) {                                                                        \
        DsxStatus status;                                                      \
        if (!_##Prefix##_valid(vec) || value == 0) return DSX_INVALID;         \
        status = Prefix##_reserve(vec, vec->size + 1);                         \
        if (status != DSX_OK) return status;                                   \
        ops(OPS_MOVE_CONSTRUCT, value, &vec->data[vec->size]);                 \
        vec->size++;                                                           \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_push_back(                                \
        Prefix##_Vector* vec, Type value                                       \
    ) {                                                                        \
        return Prefix##_push_back_copy(vec, &value);                           \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_pop_back(                                 \
        Prefix##_Vector* vec, Type* out                                        \
    ) {                                                                        \
        if (!_##Prefix##_valid(vec)) return DSX_INVALID;                       \
        if (vec->size == 0) return DSX_EMPTY;                                  \
        vec->size--;                                                           \
        if (out != 0) ops(OPS_MOVE_CONSTRUCT, &vec->data[vec->size], out);     \
        _##Prefix##_destroy_one(&vec->data[vec->size]);                        \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline Type* Prefix##_at(Prefix##_Vector* vec, int index) {         \
        if (!_##Prefix##_valid(vec) || index < 0 || index >= vec->size)        \
            return 0;                                                          \
        return &vec->data[index];                                              \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_get(                                      \
        Prefix##_Vector* vec, int index, Type* out                             \
    ) {                                                                        \
        if (!_##Prefix##_valid(vec) || out == 0 || index < 0                   \
            || index >= vec->size)                                             \
            return DSX_INVALID;                                                \
        ops(OPS_COPY_CONSTRUCT, &vec->data[index], out);                       \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_set_copy(                                 \
        Prefix##_Vector* vec, int index, const Type* value                     \
    ) {                                                                        \
        if (!_##Prefix##_valid(vec) || value == 0 || index < 0                 \
            || index >= vec->size)                                             \
            return DSX_INVALID;                                                \
        ops(OPS_COPY_ASSIGN, value, &vec->data[index]);                        \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_set_move(                                 \
        Prefix##_Vector* vec, int index, Type* value                           \
    ) {                                                                        \
        if (!_##Prefix##_valid(vec) || value == 0 || index < 0                 \
            || index >= vec->size)                                             \
            return DSX_INVALID;                                                \
        ops(OPS_MOVE_ASSIGN, value, &vec->data[index]);                        \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_set(                                      \
        Prefix##_Vector* vec, int index, Type value                            \
    ) {                                                                        \
        return Prefix##_set_copy(vec, index, &value);                          \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_insert_copy(                              \
        Prefix##_Vector* vec, int index, const Type* value                     \
    ) {                                                                        \
        int i;                                                                 \
        DsxStatus status;                                                      \
        if (!_##Prefix##_valid(vec) || value == 0 || index < 0                 \
            || index > vec->size)                                              \
            return DSX_INVALID;                                                \
        status = Prefix##_reserve(vec, vec->size + 1);                         \
        if (status != DSX_OK) return status;                                   \
        if (index == vec->size) {                                              \
            ops(OPS_COPY_CONSTRUCT, value, &vec->data[vec->size]);             \
        } else {                                                               \
            ops(OPS_MOVE_CONSTRUCT,                                            \
                &vec->data[vec->size - 1],                                     \
                &vec->data[vec->size]);                                        \
            for (i = vec->size - 1; i > index; i--)                            \
                ops(OPS_MOVE_ASSIGN, &vec->data[i - 1], &vec->data[i]);        \
            ops(OPS_COPY_ASSIGN, value, &vec->data[index]);                    \
        }                                                                      \
        vec->size++;                                                           \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_insert_move(                              \
        Prefix##_Vector* vec, int index, Type* value                           \
    ) {                                                                        \
        int i;                                                                 \
        DsxStatus status;                                                      \
        if (!_##Prefix##_valid(vec) || value == 0 || index < 0                 \
            || index > vec->size)                                              \
            return DSX_INVALID;                                                \
        status = Prefix##_reserve(vec, vec->size + 1);                         \
        if (status != DSX_OK) return status;                                   \
        if (index == vec->size) {                                              \
            ops(OPS_MOVE_CONSTRUCT, value, &vec->data[vec->size]);             \
        } else {                                                               \
            ops(OPS_MOVE_CONSTRUCT,                                            \
                &vec->data[vec->size - 1],                                     \
                &vec->data[vec->size]);                                        \
            for (i = vec->size - 1; i > index; i--)                            \
                ops(OPS_MOVE_ASSIGN, &vec->data[i - 1], &vec->data[i]);        \
            ops(OPS_MOVE_ASSIGN, value, &vec->data[index]);                    \
        }                                                                      \
        vec->size++;                                                           \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_insert(                                   \
        Prefix##_Vector* vec, int index, Type value                            \
    ) {                                                                        \
        return Prefix##_insert_copy(vec, index, &value);                       \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_remove_at(                                \
        Prefix##_Vector* vec, int index, Type* out                             \
    ) {                                                                        \
        int i;                                                                 \
        if (!_##Prefix##_valid(vec) || index < 0 || index >= vec->size)        \
            return DSX_INVALID;                                                \
        if (out != 0) ops(OPS_MOVE_CONSTRUCT, &vec->data[index], out);         \
        for (i = index; i + 1 < vec->size; i++)                                \
            ops(OPS_MOVE_ASSIGN, &vec->data[i + 1], &vec->data[i]);            \
        vec->size--;                                                           \
        _##Prefix##_destroy_one(&vec->data[vec->size]);                        \
        return DSX_OK;                                                         \
    }

#endif
