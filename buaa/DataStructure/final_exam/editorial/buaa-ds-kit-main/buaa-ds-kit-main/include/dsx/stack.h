#ifndef DSX_STACK_H
#define DSX_STACK_H

#include <stdlib.h>

#include "common.h"

#define DSX_DETAIL_STACK_PICK(_1, _2, _3, NAME, ...) NAME
#define DSX_DECLARE_STACK(...)                                                \
    DSX_DETAIL_STACK_PICK(                                                    \
        __VA_ARGS__, DSX_DECLARE_STACK_WITH_OPS, DSX_DECLARE_STACK_DEFAULT,   \
        _dsx_unused                                                           \
    )(__VA_ARGS__)

#define DSX_DECLARE_STACK_DEFAULT(Prefix, Type)                               \
    static inline void _##Prefix##_stack_default_ops(                         \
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
    DSX_DECLARE_STACK_WITH_OPS(Prefix, Type, _##Prefix##_stack_default_ops)

#define DSX_DECLARE_STACK_WITH_OPS(Prefix, Type, ops)                         \
    typedef struct Prefix##_Stack {                                           \
        Type* data;                                                           \
        int size;                                                             \
        int capacity;                                                         \
    } Prefix##_Stack;                                                         \
                                                                              \
    static inline int _##Prefix##_stack_valid(Prefix##_Stack* stack) {        \
        return stack != 0 && stack->data != 0 && stack->capacity > 0          \
               && stack->size >= 0 && stack->size <= stack->capacity;         \
    }                                                                         \
                                                                              \
    static inline void _##Prefix##_stack_destroy_one(Type* value) {           \
        ops(DSX_OP_DESTROY, value, 0);                                        \
    }                                                                         \
                                                                              \
    static inline void _##Prefix##_stack_destroy_range(                       \
        Prefix##_Stack* stack, int first, int last                            \
    ) {                                                                       \
        int i;                                                                \
        for (i = first; i < last; i++)                                        \
            _##Prefix##_stack_destroy_one(&stack->data[i]);                   \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_init(                                    \
        Prefix##_Stack* stack, int initial_capacity                           \
    ) {                                                                       \
        if (stack == 0 || initial_capacity < 0) return DSX_INVALID;           \
        if (initial_capacity == 0) initial_capacity = 1;                      \
        stack->data = (Type*)malloc(sizeof(Type) * (size_t)initial_capacity); \
        if (stack->data == 0) {                                               \
            stack->size = 0;                                                  \
            stack->capacity = 0;                                              \
            return DSX_NOMEM;                                                 \
        }                                                                     \
        stack->size = 0;                                                      \
        stack->capacity = initial_capacity;                                   \
        return DSX_OK;                                                        \
    }                                                                         \
                                                                              \
    static inline void Prefix##_destroy(Prefix##_Stack* stack) {              \
        if (stack == 0) return;                                               \
        if (stack->data != 0)                                                 \
            _##Prefix##_stack_destroy_range(stack, 0, stack->size);           \
        free(stack->data);                                                    \
        stack->data = 0;                                                      \
        stack->size = 0;                                                      \
        stack->capacity = 0;                                                  \
    }                                                                         \
                                                                              \
    static inline void Prefix##_clear(Prefix##_Stack* stack) {                \
        if (!_##Prefix##_stack_valid(stack)) return;                          \
        _##Prefix##_stack_destroy_range(stack, 0, stack->size);               \
        stack->size = 0;                                                      \
    }                                                                         \
                                                                              \
    static inline int Prefix##_empty(Prefix##_Stack* stack) {                 \
        return stack == 0 || stack->size == 0;                                \
    }                                                                         \
                                                                              \
    static inline int Prefix##_size(Prefix##_Stack* stack) {                  \
        return stack == 0 ? 0 : stack->size;                                  \
    }                                                                         \
                                                                              \
    static inline int Prefix##_capacity(Prefix##_Stack* stack) {              \
        return stack == 0 ? 0 : stack->capacity;                              \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_reserve(                                 \
        Prefix##_Stack* stack, int capacity                                   \
    ) {                                                                       \
        Type* next;                                                           \
        int next_capacity;                                                    \
        int i;                                                                \
        if (!_##Prefix##_stack_valid(stack) || capacity < 0)                  \
            return DSX_INVALID;                                               \
        if (capacity <= stack->capacity) return DSX_OK;                       \
        next_capacity = stack->capacity > 0 ? stack->capacity : 1;            \
        while (next_capacity < capacity) next_capacity *= 2;                  \
        next = (Type*)malloc(sizeof(Type) * (size_t)next_capacity);           \
        if (next == 0) return DSX_NOMEM;                                      \
        for (i = 0; i < stack->size; i++)                                     \
            ops(DSX_OP_MOVE_CONSTRUCT, &stack->data[i], &next[i]);            \
        _##Prefix##_stack_destroy_range(stack, 0, stack->size);               \
        free(stack->data);                                                    \
        stack->data = next;                                                   \
        stack->capacity = next_capacity;                                      \
        return DSX_OK;                                                        \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_push_copy(                               \
        Prefix##_Stack* stack, const Type* value                              \
    ) {                                                                       \
        DsxStatus status;                                                     \
        if (!_##Prefix##_stack_valid(stack) || value == 0)                    \
            return DSX_INVALID;                                               \
        status = Prefix##_reserve(stack, stack->size + 1);                    \
        if (status != DSX_OK) return status;                                  \
        ops(DSX_OP_COPY_CONSTRUCT, value, &stack->data[stack->size]);         \
        stack->size++;                                                        \
        return DSX_OK;                                                        \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_push_move(                               \
        Prefix##_Stack* stack, Type* value                                    \
    ) {                                                                       \
        DsxStatus status;                                                     \
        if (!_##Prefix##_stack_valid(stack) || value == 0)                    \
            return DSX_INVALID;                                               \
        status = Prefix##_reserve(stack, stack->size + 1);                    \
        if (status != DSX_OK) return status;                                  \
        ops(DSX_OP_MOVE_CONSTRUCT, value, &stack->data[stack->size]);         \
        stack->size++;                                                        \
        return DSX_OK;                                                        \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_push(Prefix##_Stack* stack, Type value) {\
        return Prefix##_push_copy(stack, &value);                             \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_pop(Prefix##_Stack* stack, Type* out) {  \
        if (!_##Prefix##_stack_valid(stack)) return DSX_INVALID;              \
        if (stack->size == 0) return DSX_EMPTY;                               \
        stack->size--;                                                        \
        if (out != 0)                                                         \
            ops(DSX_OP_MOVE_CONSTRUCT, &stack->data[stack->size], out);       \
        _##Prefix##_stack_destroy_one(&stack->data[stack->size]);             \
        return DSX_OK;                                                        \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_peek(Prefix##_Stack* stack, Type* out) { \
        if (!_##Prefix##_stack_valid(stack) || out == 0)                      \
            return DSX_INVALID;                                               \
        if (stack->size == 0) return DSX_EMPTY;                               \
        ops(DSX_OP_COPY_CONSTRUCT, &stack->data[stack->size - 1], out);       \
        return DSX_OK;                                                        \
    }

#endif
