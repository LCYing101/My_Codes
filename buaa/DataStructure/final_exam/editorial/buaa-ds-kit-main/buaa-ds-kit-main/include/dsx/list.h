#ifndef DSX_LIST_H
#define DSX_LIST_H

#include <stdlib.h>

#include "common.h"

#define DSX_DETAIL_FORWARD_LIST_PICK(_1, _2, _3, NAME, ...) NAME
#define DSX_DECLARE_FORWARD_LIST(...)                                                                                            \
    DSX_DETAIL_FORWARD_LIST_PICK(__VA_ARGS__, DSX_DECLARE_FORWARD_LIST_WITH_OPS, DSX_DECLARE_FORWARD_LIST_DEFAULT, _dsx_unused)( \
        __VA_ARGS__                                                                                                              \
    )

#define DSX_DECLARE_FORWARD_LIST_DEFAULT(Prefix, Type)      \
    static inline void _##Prefix##_flist_default_ops(       \
        DsxElementOp op, const Type* src, Type* dest        \
    ) {                                                     \
        Type zero = {0};                                    \
        switch (op) {                                       \
        case DSX_OP_DEFAULT_CONSTRUCT: *dest = zero; break; \
        case DSX_OP_COPY_CONSTRUCT:                         \
        case DSX_OP_MOVE_CONSTRUCT:                         \
        case DSX_OP_COPY_ASSIGN:                            \
        case DSX_OP_MOVE_ASSIGN: *dest = *src; break;       \
        case DSX_OP_DESTROY:                                \
            (void)src;                                      \
            (void)dest;                                     \
            break;                                          \
        }                                                   \
    }                                                       \
    DSX_DECLARE_FORWARD_LIST_WITH_OPS(                      \
        Prefix, Type, _##Prefix##_flist_default_ops         \
    )

#define DSX_DECLARE_FORWARD_LIST_WITH_OPS(Prefix, Type, ops)                   \
    typedef struct Prefix##_ForwardListNode {                                  \
        Type data;                                                             \
        struct Prefix##_ForwardListNode* next;                                 \
    } Prefix##_ForwardListNode;                                                \
                                                                               \
    typedef struct Prefix##_ForwardList {                                      \
        Prefix##_ForwardListNode* head;                                        \
        Prefix##_ForwardListNode* tail;                                        \
        int size;                                                              \
    } Prefix##_ForwardList;                                                    \
                                                                               \
    static inline DsxStatus Prefix##_init(Prefix##_ForwardList* list) {        \
        if (list == 0) return DSX_INVALID;                                     \
        list->head = 0;                                                        \
        list->tail = 0;                                                        \
        list->size = 0;                                                        \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline Prefix##_ForwardListNode* _##Prefix##_flist_new_copy(        \
        const Type* value                                                      \
    ) {                                                                        \
        Prefix##_ForwardListNode* node;                                        \
        node = (Prefix##_ForwardListNode*)malloc(                              \
            sizeof(Prefix##_ForwardListNode)                                   \
        );                                                                     \
        if (node == 0) return 0;                                               \
        ops(DSX_OP_COPY_CONSTRUCT, value, &node->data);                        \
        node->next = 0;                                                        \
        return node;                                                           \
    }                                                                          \
                                                                               \
    static inline Prefix##_ForwardListNode* _##Prefix##_flist_new_move(        \
        Type* value                                                            \
    ) {                                                                        \
        Prefix##_ForwardListNode* node;                                        \
        node = (Prefix##_ForwardListNode*)malloc(                              \
            sizeof(Prefix##_ForwardListNode)                                   \
        );                                                                     \
        if (node == 0) return 0;                                               \
        ops(DSX_OP_MOVE_CONSTRUCT, value, &node->data);                        \
        node->next = 0;                                                        \
        return node;                                                           \
    }                                                                          \
                                                                               \
    static inline void _##Prefix##_flist_destroy_node(                         \
        Prefix##_ForwardListNode* node                                         \
    ) {                                                                        \
        if (node == 0) return;                                                 \
        ops(DSX_OP_DESTROY, &node->data, 0);                                   \
        free(node);                                                            \
    }                                                                          \
                                                                               \
    static inline void Prefix##_clear(Prefix##_ForwardList* list) {            \
        Prefix##_ForwardListNode* node;                                        \
        Prefix##_ForwardListNode* next;                                        \
        if (list == 0) return;                                                 \
        node = list->head;                                                     \
        while (node != 0) {                                                    \
            next = node->next;                                                 \
            _##Prefix##_flist_destroy_node(node);                              \
            node = next;                                                       \
        }                                                                      \
        list->head = 0;                                                        \
        list->tail = 0;                                                        \
        list->size = 0;                                                        \
    }                                                                          \
                                                                               \
    static inline void Prefix##_destroy(Prefix##_ForwardList* list) {          \
        Prefix##_clear(list);                                                  \
    }                                                                          \
                                                                               \
    static inline int Prefix##_empty(Prefix##_ForwardList* list) {             \
        return list == 0 || list->size == 0;                                   \
    }                                                                          \
                                                                               \
    static inline int Prefix##_size(Prefix##_ForwardList* list) {              \
        return list == 0 ? 0 : list->size;                                     \
    }                                                                          \
                                                                               \
    static inline Type* Prefix##_front(Prefix##_ForwardList* list) {           \
        return list == 0 || list->head == 0 ? 0 : &list->head->data;           \
    }                                                                          \
                                                                               \
    static inline Type* Prefix##_back(Prefix##_ForwardList* list) {            \
        return list == 0 || list->tail == 0 ? 0 : &list->tail->data;           \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_push_front_copy(                          \
        Prefix##_ForwardList* list, const Type* value                          \
    ) {                                                                        \
        Prefix##_ForwardListNode* node;                                        \
        if (list == 0 || value == 0) return DSX_INVALID;                       \
        node = _##Prefix##_flist_new_copy(value);                              \
        if (node == 0) return DSX_NOMEM;                                       \
        node->next = list->head;                                               \
        list->head = node;                                                     \
        if (list->tail == 0) list->tail = node;                                \
        list->size++;                                                          \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_push_front_move(                          \
        Prefix##_ForwardList* list, Type* value                                \
    ) {                                                                        \
        Prefix##_ForwardListNode* node;                                        \
        if (list == 0 || value == 0) return DSX_INVALID;                       \
        node = _##Prefix##_flist_new_move(value);                              \
        if (node == 0) return DSX_NOMEM;                                       \
        node->next = list->head;                                               \
        list->head = node;                                                     \
        if (list->tail == 0) list->tail = node;                                \
        list->size++;                                                          \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_push_front(                               \
        Prefix##_ForwardList* list, Type value                                 \
    ) {                                                                        \
        return Prefix##_push_front_copy(list, &value);                         \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_push_back_copy(                           \
        Prefix##_ForwardList* list, const Type* value                          \
    ) {                                                                        \
        Prefix##_ForwardListNode* node;                                        \
        if (list == 0 || value == 0) return DSX_INVALID;                       \
        node = _##Prefix##_flist_new_copy(value);                              \
        if (node == 0) return DSX_NOMEM;                                       \
        if (list->tail == 0) list->head = node;                                \
        else list->tail->next = node;                                          \
        list->tail = node;                                                     \
        list->size++;                                                          \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_push_back_move(                           \
        Prefix##_ForwardList* list, Type* value                                \
    ) {                                                                        \
        Prefix##_ForwardListNode* node;                                        \
        if (list == 0 || value == 0) return DSX_INVALID;                       \
        node = _##Prefix##_flist_new_move(value);                              \
        if (node == 0) return DSX_NOMEM;                                       \
        if (list->tail == 0) list->head = node;                                \
        else list->tail->next = node;                                          \
        list->tail = node;                                                     \
        list->size++;                                                          \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_push_back(                                \
        Prefix##_ForwardList* list, Type value                                 \
    ) {                                                                        \
        return Prefix##_push_back_copy(list, &value);                          \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_pop_front(                                \
        Prefix##_ForwardList* list, Type* out                                  \
    ) {                                                                        \
        Prefix##_ForwardListNode* node;                                        \
        if (list == 0) return DSX_INVALID;                                     \
        if (list->head == 0) return DSX_EMPTY;                                 \
        node = list->head;                                                     \
        list->head = node->next;                                               \
        if (list->tail == node) list->tail = list->head;                       \
        list->size--;                                                          \
        if (out != 0) ops(DSX_OP_MOVE_CONSTRUCT, &node->data, out);            \
        _##Prefix##_flist_destroy_node(node);                                  \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_insert_after_copy(                        \
        Prefix##_ForwardList* list,                                            \
        Prefix##_ForwardListNode* pos,                                         \
        const Type* value                                                      \
    ) {                                                                        \
        Prefix##_ForwardListNode* node;                                        \
        if (list == 0 || pos == 0 || value == 0) return DSX_INVALID;           \
        node = _##Prefix##_flist_new_copy(value);                              \
        if (node == 0) return DSX_NOMEM;                                       \
        node->next = pos->next;                                                \
        pos->next = node;                                                      \
        if (list->tail == pos) list->tail = node;                              \
        list->size++;                                                          \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_insert_after_move(                        \
        Prefix##_ForwardList* list, Prefix##_ForwardListNode* pos, Type* value \
    ) {                                                                        \
        Prefix##_ForwardListNode* node;                                        \
        if (list == 0 || pos == 0 || value == 0) return DSX_INVALID;           \
        node = _##Prefix##_flist_new_move(value);                              \
        if (node == 0) return DSX_NOMEM;                                       \
        node->next = pos->next;                                                \
        pos->next = node;                                                      \
        if (list->tail == pos) list->tail = node;                              \
        list->size++;                                                          \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_insert_after(                             \
        Prefix##_ForwardList* list, Prefix##_ForwardListNode* pos, Type value  \
    ) {                                                                        \
        return Prefix##_insert_after_copy(list, pos, &value);                  \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_remove_after(                             \
        Prefix##_ForwardList* list, Prefix##_ForwardListNode* pos, Type* out   \
    ) {                                                                        \
        Prefix##_ForwardListNode* node;                                        \
        if (list == 0 || pos == 0) return DSX_INVALID;                         \
        if (pos->next == 0) return DSX_NOT_FOUND;                              \
        node = pos->next;                                                      \
        pos->next = node->next;                                                \
        if (list->tail == node) list->tail = pos;                              \
        list->size--;                                                          \
        if (out != 0) ops(DSX_OP_MOVE_CONSTRUCT, &node->data, out);            \
        _##Prefix##_flist_destroy_node(node);                                  \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline Prefix##_ForwardListNode* Prefix##_find(                     \
        Prefix##_ForwardList* list, int (*pred)(const Type*, void*), void* ctx \
    ) {                                                                        \
        Prefix##_ForwardListNode* node;                                        \
        if (list == 0 || pred == 0) return 0;                                  \
        for (node = list->head; node != 0; node = node->next)                  \
            if (pred(&node->data, ctx)) return node;                           \
        return 0;                                                              \
    }                                                                          \
                                                                               \
    static inline void Prefix##_walk(                                          \
        Prefix##_ForwardList* list, void (*visit)(Type*, void*), void* ctx     \
    ) {                                                                        \
        Prefix##_ForwardListNode* node;                                        \
        if (list == 0 || visit == 0) return;                                   \
        for (node = list->head; node != 0; node = node->next)                  \
            visit(&node->data, ctx);                                           \
    }

#define DSX_DETAIL_LIST_PICK(_1, _2, _3, NAME, ...) NAME
#define DSX_DECLARE_LIST(...)                                                                            \
    DSX_DETAIL_LIST_PICK(__VA_ARGS__, DSX_DECLARE_LIST_WITH_OPS, DSX_DECLARE_LIST_DEFAULT, _dsx_unused)( \
        __VA_ARGS__                                                                                      \
    )

#define DSX_DECLARE_LIST_DEFAULT(Prefix, Type)              \
    static inline void _##Prefix##_list_default_ops(        \
        DsxElementOp op, const Type* src, Type* dest        \
    ) {                                                     \
        Type zero = {0};                                    \
        switch (op) {                                       \
        case DSX_OP_DEFAULT_CONSTRUCT: *dest = zero; break; \
        case DSX_OP_COPY_CONSTRUCT:                         \
        case DSX_OP_MOVE_CONSTRUCT:                         \
        case DSX_OP_COPY_ASSIGN:                            \
        case DSX_OP_MOVE_ASSIGN: *dest = *src; break;       \
        case DSX_OP_DESTROY:                                \
            (void)src;                                      \
            (void)dest;                                     \
            break;                                          \
        }                                                   \
    }                                                       \
    DSX_DECLARE_LIST_WITH_OPS(Prefix, Type, _##Prefix##_list_default_ops)

#define DSX_DECLARE_LIST_WITH_OPS(Prefix, Type, ops)                          \
    typedef struct Prefix##_ListNode {                                        \
        Type data;                                                            \
        struct Prefix##_ListNode* prev;                                       \
        struct Prefix##_ListNode* next;                                       \
    } Prefix##_ListNode;                                                      \
                                                                              \
    typedef struct Prefix##_List {                                            \
        Prefix##_ListNode* head;                                              \
        Prefix##_ListNode* tail;                                              \
        int size;                                                             \
    } Prefix##_List;                                                          \
                                                                              \
    static inline DsxStatus Prefix##_init(Prefix##_List* list) {              \
        if (list == 0) return DSX_INVALID;                                    \
        list->head = 0;                                                       \
        list->tail = 0;                                                       \
        list->size = 0;                                                       \
        return DSX_OK;                                                        \
    }                                                                         \
                                                                              \
    static inline Prefix##_ListNode* _##Prefix##_list_new_copy(               \
        const Type* value                                                     \
    ) {                                                                       \
        Prefix##_ListNode* node;                                              \
        node = (Prefix##_ListNode*)malloc(sizeof(Prefix##_ListNode));         \
        if (node == 0) return 0;                                              \
        ops(DSX_OP_COPY_CONSTRUCT, value, &node->data);                       \
        node->prev = 0;                                                       \
        node->next = 0;                                                       \
        return node;                                                          \
    }                                                                         \
                                                                              \
    static inline Prefix##_ListNode* _##Prefix##_list_new_move(Type* value) { \
        Prefix##_ListNode* node;                                              \
        node = (Prefix##_ListNode*)malloc(sizeof(Prefix##_ListNode));         \
        if (node == 0) return 0;                                              \
        ops(DSX_OP_MOVE_CONSTRUCT, value, &node->data);                       \
        node->prev = 0;                                                       \
        node->next = 0;                                                       \
        return node;                                                          \
    }                                                                         \
                                                                              \
    static inline void _##Prefix##_list_destroy_node(                         \
        Prefix##_ListNode* node                                               \
    ) {                                                                       \
        if (node == 0) return;                                                \
        ops(DSX_OP_DESTROY, &node->data, 0);                                  \
        free(node);                                                           \
    }                                                                         \
                                                                              \
    static inline void Prefix##_clear(Prefix##_List* list) {                  \
        Prefix##_ListNode* node;                                              \
        Prefix##_ListNode* next;                                              \
        if (list == 0) return;                                                \
        node = list->head;                                                    \
        while (node != 0) {                                                   \
            next = node->next;                                                \
            _##Prefix##_list_destroy_node(node);                              \
            node = next;                                                      \
        }                                                                     \
        list->head = 0;                                                       \
        list->tail = 0;                                                       \
        list->size = 0;                                                       \
    }                                                                         \
                                                                              \
    static inline void Prefix##_destroy(Prefix##_List* list) {                \
        Prefix##_clear(list);                                                 \
    }                                                                         \
                                                                              \
    static inline int Prefix##_empty(Prefix##_List* list) {                   \
        return list == 0 || list->size == 0;                                  \
    }                                                                         \
                                                                              \
    static inline int Prefix##_size(Prefix##_List* list) {                    \
        return list == 0 ? 0 : list->size;                                    \
    }                                                                         \
                                                                              \
    static inline Type* Prefix##_front(Prefix##_List* list) {                 \
        return list == 0 || list->head == 0 ? 0 : &list->head->data;          \
    }                                                                         \
                                                                              \
    static inline Type* Prefix##_back(Prefix##_List* list) {                  \
        return list == 0 || list->tail == 0 ? 0 : &list->tail->data;          \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_push_front_copy(                         \
        Prefix##_List* list, const Type* value                                \
    ) {                                                                       \
        Prefix##_ListNode* node;                                              \
        if (list == 0 || value == 0) return DSX_INVALID;                      \
        node = _##Prefix##_list_new_copy(value);                              \
        if (node == 0) return DSX_NOMEM;                                      \
        node->next = list->head;                                              \
        if (list->head != 0) list->head->prev = node;                         \
        else list->tail = node;                                               \
        list->head = node;                                                    \
        list->size++;                                                         \
        return DSX_OK;                                                        \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_push_front_move(                         \
        Prefix##_List* list, Type* value                                      \
    ) {                                                                       \
        Prefix##_ListNode* node;                                              \
        if (list == 0 || value == 0) return DSX_INVALID;                      \
        node = _##Prefix##_list_new_move(value);                              \
        if (node == 0) return DSX_NOMEM;                                      \
        node->next = list->head;                                              \
        if (list->head != 0) list->head->prev = node;                         \
        else list->tail = node;                                               \
        list->head = node;                                                    \
        list->size++;                                                         \
        return DSX_OK;                                                        \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_push_front(                              \
        Prefix##_List* list, Type value                                       \
    ) {                                                                       \
        return Prefix##_push_front_copy(list, &value);                        \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_push_back_copy(                          \
        Prefix##_List* list, const Type* value                                \
    ) {                                                                       \
        Prefix##_ListNode* node;                                              \
        if (list == 0 || value == 0) return DSX_INVALID;                      \
        node = _##Prefix##_list_new_copy(value);                              \
        if (node == 0) return DSX_NOMEM;                                      \
        node->prev = list->tail;                                              \
        if (list->tail != 0) list->tail->next = node;                         \
        else list->head = node;                                               \
        list->tail = node;                                                    \
        list->size++;                                                         \
        return DSX_OK;                                                        \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_push_back_move(                          \
        Prefix##_List* list, Type* value                                      \
    ) {                                                                       \
        Prefix##_ListNode* node;                                              \
        if (list == 0 || value == 0) return DSX_INVALID;                      \
        node = _##Prefix##_list_new_move(value);                              \
        if (node == 0) return DSX_NOMEM;                                      \
        node->prev = list->tail;                                              \
        if (list->tail != 0) list->tail->next = node;                         \
        else list->head = node;                                               \
        list->tail = node;                                                    \
        list->size++;                                                         \
        return DSX_OK;                                                        \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_push_back(                               \
        Prefix##_List* list, Type value                                       \
    ) {                                                                       \
        return Prefix##_push_back_copy(list, &value);                         \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_pop_front(                               \
        Prefix##_List* list, Type* out                                        \
    ) {                                                                       \
        Prefix##_ListNode* node;                                              \
        if (list == 0) return DSX_INVALID;                                    \
        if (list->head == 0) return DSX_EMPTY;                                \
        node = list->head;                                                    \
        list->head = node->next;                                              \
        if (list->head != 0) list->head->prev = 0;                            \
        else list->tail = 0;                                                  \
        list->size--;                                                         \
        if (out != 0) ops(DSX_OP_MOVE_CONSTRUCT, &node->data, out);           \
        _##Prefix##_list_destroy_node(node);                                  \
        return DSX_OK;                                                        \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_pop_back(                                \
        Prefix##_List* list, Type* out                                        \
    ) {                                                                       \
        Prefix##_ListNode* node;                                              \
        if (list == 0) return DSX_INVALID;                                    \
        if (list->tail == 0) return DSX_EMPTY;                                \
        node = list->tail;                                                    \
        list->tail = node->prev;                                              \
        if (list->tail != 0) list->tail->next = 0;                            \
        else list->head = 0;                                                  \
        list->size--;                                                         \
        if (out != 0) ops(DSX_OP_MOVE_CONSTRUCT, &node->data, out);           \
        _##Prefix##_list_destroy_node(node);                                  \
        return DSX_OK;                                                        \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_insert_before_copy(                      \
        Prefix##_List* list, Prefix##_ListNode* pos, const Type* value        \
    ) {                                                                       \
        Prefix##_ListNode* node;                                              \
        if (list == 0 || pos == 0 || value == 0) return DSX_INVALID;          \
        if (pos == list->head) return Prefix##_push_front_copy(list, value);  \
        node = _##Prefix##_list_new_copy(value);                              \
        if (node == 0) return DSX_NOMEM;                                      \
        node->prev = pos->prev;                                               \
        node->next = pos;                                                     \
        pos->prev->next = node;                                               \
        pos->prev = node;                                                     \
        list->size++;                                                         \
        return DSX_OK;                                                        \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_insert_before_move(                      \
        Prefix##_List* list, Prefix##_ListNode* pos, Type* value              \
    ) {                                                                       \
        Prefix##_ListNode* node;                                              \
        if (list == 0 || pos == 0 || value == 0) return DSX_INVALID;          \
        if (pos == list->head) return Prefix##_push_front_move(list, value);  \
        node = _##Prefix##_list_new_move(value);                              \
        if (node == 0) return DSX_NOMEM;                                      \
        node->prev = pos->prev;                                               \
        node->next = pos;                                                     \
        pos->prev->next = node;                                               \
        pos->prev = node;                                                     \
        list->size++;                                                         \
        return DSX_OK;                                                        \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_insert_before(                           \
        Prefix##_List* list, Prefix##_ListNode* pos, Type value               \
    ) {                                                                       \
        return Prefix##_insert_before_copy(list, pos, &value);                \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_insert_after_copy(                       \
        Prefix##_List* list, Prefix##_ListNode* pos, const Type* value        \
    ) {                                                                       \
        Prefix##_ListNode* node;                                              \
        if (list == 0 || pos == 0 || value == 0) return DSX_INVALID;          \
        if (pos == list->tail) return Prefix##_push_back_copy(list, value);   \
        node = _##Prefix##_list_new_copy(value);                              \
        if (node == 0) return DSX_NOMEM;                                      \
        node->prev = pos;                                                     \
        node->next = pos->next;                                               \
        pos->next->prev = node;                                               \
        pos->next = node;                                                     \
        list->size++;                                                         \
        return DSX_OK;                                                        \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_insert_after_move(                       \
        Prefix##_List* list, Prefix##_ListNode* pos, Type* value              \
    ) {                                                                       \
        Prefix##_ListNode* node;                                              \
        if (list == 0 || pos == 0 || value == 0) return DSX_INVALID;          \
        if (pos == list->tail) return Prefix##_push_back_move(list, value);   \
        node = _##Prefix##_list_new_move(value);                              \
        if (node == 0) return DSX_NOMEM;                                      \
        node->prev = pos;                                                     \
        node->next = pos->next;                                               \
        pos->next->prev = node;                                               \
        pos->next = node;                                                     \
        list->size++;                                                         \
        return DSX_OK;                                                        \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_insert_after(                            \
        Prefix##_List* list, Prefix##_ListNode* pos, Type value               \
    ) {                                                                       \
        return Prefix##_insert_after_copy(list, pos, &value);                 \
    }                                                                         \
                                                                              \
    static inline DsxStatus Prefix##_remove(                                  \
        Prefix##_List* list, Prefix##_ListNode* node, Type* out               \
    ) {                                                                       \
        if (list == 0 || node == 0) return DSX_INVALID;                       \
        if (node->prev != 0) node->prev->next = node->next;                   \
        else list->head = node->next;                                         \
        if (node->next != 0) node->next->prev = node->prev;                   \
        else list->tail = node->prev;                                         \
        list->size--;                                                         \
        if (out != 0) ops(DSX_OP_MOVE_CONSTRUCT, &node->data, out);           \
        _##Prefix##_list_destroy_node(node);                                  \
        return DSX_OK;                                                        \
    }                                                                         \
                                                                              \
    static inline Prefix##_ListNode* Prefix##_find(                           \
        Prefix##_List* list, int (*pred)(const Type*, void*), void* ctx       \
    ) {                                                                       \
        Prefix##_ListNode* node;                                              \
        if (list == 0 || pred == 0) return 0;                                 \
        for (node = list->head; node != 0; node = node->next)                 \
            if (pred(&node->data, ctx)) return node;                          \
        return 0;                                                             \
    }                                                                         \
                                                                              \
    static inline void Prefix##_walk(                                         \
        Prefix##_List* list, void (*visit)(Type*, void*), void* ctx           \
    ) {                                                                       \
        Prefix##_ListNode* node;                                              \
        if (list == 0 || visit == 0) return;                                  \
        for (node = list->head; node != 0; node = node->next)                 \
            visit(&node->data, ctx);                                          \
    }                                                                         \
                                                                              \
    static inline void Prefix##_walk_reverse(                                 \
        Prefix##_List* list, void (*visit)(Type*, void*), void* ctx           \
    ) {                                                                       \
        Prefix##_ListNode* node;                                              \
        if (list == 0 || visit == 0) return;                                  \
        for (node = list->tail; node != 0; node = node->prev)                 \
            visit(&node->data, ctx);                                          \
    }

#endif
