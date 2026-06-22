#ifndef DSX_STRING_H
#define DSX_STRING_H

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "common.h"

typedef struct DsxString {
    char* data;
    int size;
    int capacity;
} DsxString;

typedef struct DsxStringList {
    DsxString* items;
    int size;
    int capacity;
} DsxStringList;

static inline DsxStatus dsx_string_init(DsxString* s);
static inline DsxStatus dsx_string_from_cstr(DsxString* s, const char* cstr);
static inline DsxStatus dsx_string_from_n(
    DsxString* s, const char* data, int n
);
static inline void dsx_string_free(DsxString* s);

static inline int _dsx_string_cstr_len(const char* s) {
    int n = 0;
    if (s == 0) return 0;
    while (s[n] != '\0') n++;
    return n;
}

static inline DsxStatus _dsx_string_grow(DsxString* s, int needed_capacity) {
    char* next;
    int next_capacity;
    if (s == 0 || needed_capacity < 1) return DSX_INVALID;
    if (s->capacity >= needed_capacity) return DSX_OK;
    next_capacity = s->capacity > 0 ? s->capacity : 1;
    while (next_capacity < needed_capacity) next_capacity *= 2;
    next = (char*)realloc(s->data, (size_t)next_capacity);
    if (next == 0) return DSX_NOMEM;
    s->data = next;
    s->capacity = next_capacity;
    return DSX_OK;
}

static inline DsxStatus _dsx_string_copy_n(
    DsxString* s, const char* data, int n
) {
    DsxStatus status;
    if (s == 0 || data == 0 || n < 0) return DSX_INVALID;
    status = _dsx_string_grow(s, n + 1);
    if (status != DSX_OK) return status;
    if (n > 0) memcpy(s->data, data, (size_t)n);
    s->data[n] = '\0';
    s->size = n;
    return DSX_OK;
}

static inline DsxStatus _dsx_string_list_grow(
    DsxStringList* list, int needed_capacity
) {
    DsxString* next;
    int next_capacity;
    if (list == 0 || needed_capacity < 0) return DSX_INVALID;
    if (list->capacity >= needed_capacity) return DSX_OK;
    next_capacity = list->capacity > 0 ? list->capacity : 1;
    while (next_capacity < needed_capacity) next_capacity *= 2;
    next = (DsxString*)realloc(
        list->items, sizeof(DsxString) * (size_t)next_capacity
    );
    if (next == 0) return DSX_NOMEM;
    list->items = next;
    list->capacity = next_capacity;
    return DSX_OK;
}

static inline DsxStatus _dsx_string_list_push_n(
    DsxStringList* list, const char* data, int n
) {
    DsxStatus status;
    DsxString item;
    if (list == 0 || data == 0 || n < 0) return DSX_INVALID;
    status = _dsx_string_list_grow(list, list->size + 1);
    if (status != DSX_OK) return status;
    status = dsx_string_from_n(&item, data, n);
    if (status != DSX_OK) return status;
    list->items[list->size++] = item;
    return DSX_OK;
}

static inline DsxStatus dsx_string_init(DsxString* s) {
    if (s == 0) return DSX_INVALID;
    s->data = (char*)malloc(1);
    if (s->data == 0) {
        s->size = 0;
        s->capacity = 0;
        return DSX_NOMEM;
    }
    s->data[0] = '\0';
    s->size = 0;
    s->capacity = 1;
    return DSX_OK;
}

static inline DsxStatus dsx_string_from_cstr(DsxString* s, const char* cstr) {
    DsxStatus status;
    if (s == 0 || cstr == 0) return DSX_INVALID;
    status = dsx_string_init(s);
    if (status != DSX_OK) return status;
    status = _dsx_string_copy_n(s, cstr, _dsx_string_cstr_len(cstr));
    if (status != DSX_OK) dsx_string_free(s);
    return status;
}

static inline DsxStatus dsx_string_from_n(
    DsxString* s, const char* data, int n
) {
    DsxStatus status;
    if (s == 0 || data == 0 || n < 0) return DSX_INVALID;
    status = dsx_string_init(s);
    if (status != DSX_OK) return status;
    status = _dsx_string_copy_n(s, data, n);
    if (status != DSX_OK) dsx_string_free(s);
    return status;
}

static inline void dsx_string_free(DsxString* s) {
    if (s == 0) return;
    free(s->data);
    s->data = 0;
    s->size = 0;
    s->capacity = 0;
}

static inline const char* dsx_string_c_str(const DsxString* s) {
    if (s == 0 || s->data == 0) return "";
    return s->data;
}

static inline int dsx_string_size(const DsxString* s) {
    if (s == 0 || s->data == 0) return 0;
    return s->size;
}

static inline int dsx_string_empty(const DsxString* s) {
    return dsx_string_size(s) == 0;
}

static inline void dsx_string_clear(DsxString* s) {
    if (s == 0 || s->data == 0) return;
    s->size = 0;
    s->data[0] = '\0';
}

static inline DsxStatus dsx_string_reserve(DsxString* s, int capacity) {
    if (s == 0 || s->data == 0 || capacity < 1) return DSX_INVALID;
    return _dsx_string_grow(s, capacity);
}

static inline DsxStatus dsx_string_at(
    const DsxString* s, int index, char* out
) {
    if (s == 0 || s->data == 0 || out == 0 || index < 0 || index >= s->size) {
        return DSX_INVALID;
    }
    *out = s->data[index];
    return DSX_OK;
}

static inline DsxStatus dsx_string_set(DsxString* s, int index, char ch) {
    if (s == 0 || s->data == 0 || index < 0 || index >= s->size)
        return DSX_INVALID;
    s->data[index] = ch;
    return DSX_OK;
}

static inline DsxStatus dsx_string_push_back(DsxString* s, char ch) {
    DsxStatus status;
    if (s == 0 || s->data == 0) return DSX_INVALID;
    status = _dsx_string_grow(s, s->size + 2);
    if (status != DSX_OK) return status;
    s->data[s->size++] = ch;
    s->data[s->size] = '\0';
    return DSX_OK;
}

static inline DsxStatus dsx_string_pop_back(DsxString* s, char* out) {
    if (s == 0 || s->data == 0) return DSX_INVALID;
    if (s->size == 0) return DSX_EMPTY;
    if (out != 0) *out = s->data[s->size - 1];
    s->size--;
    s->data[s->size] = '\0';
    return DSX_OK;
}

static inline DsxStatus dsx_string_assign_cstr(DsxString* s, const char* cstr) {
    if (cstr == 0) return DSX_INVALID;
    return _dsx_string_copy_n(s, cstr, _dsx_string_cstr_len(cstr));
}

static inline DsxStatus dsx_string_append_cstr(
    DsxString* s, const char* suffix
) {
    DsxStatus status;
    int n;
    if (s == 0 || s->data == 0 || suffix == 0) return DSX_INVALID;
    n = _dsx_string_cstr_len(suffix);
    status = _dsx_string_grow(s, s->size + n + 1);
    if (status != DSX_OK) return status;
    if (n > 0) memcpy(s->data + s->size, suffix, (size_t)n);
    s->size += n;
    s->data[s->size] = '\0';
    return DSX_OK;
}

static inline DsxStatus dsx_string_append(
    DsxString* s, const DsxString* suffix
) {
    if (suffix == 0 || suffix->data == 0) return DSX_INVALID;
    return dsx_string_append_cstr(s, suffix->data);
}

static inline DsxStatus dsx_string_concat(
    const DsxString* a, const DsxString* b, DsxString* out
) {
    DsxStatus status;
    if (a == 0 || b == 0 || a->data == 0 || b->data == 0 || out == 0)
        return DSX_INVALID;
    status = dsx_string_from_n(out, a->data, a->size);
    if (status != DSX_OK) return status;
    status = dsx_string_append(out, b);
    if (status != DSX_OK) dsx_string_free(out);
    return status;
}

static inline DsxStatus dsx_string_slice(
    const DsxString* s, int start, int len, DsxString* out
) {
    if (s == 0 || s->data == 0 || out == 0 || start < 0 || len < 0
        || start > s->size || len > s->size - start) {
        return DSX_INVALID;
    }
    return dsx_string_from_n(out, s->data + start, len);
}

static inline DsxStatus dsx_string_reverse(DsxString* s) {
    int i, j;
    char tmp;
    if (s == 0 || s->data == 0) return DSX_INVALID;
    for (i = 0, j = s->size - 1; i < j; i++, j--) {
        tmp = s->data[i];
        s->data[i] = s->data[j];
        s->data[j] = tmp;
    }
    return DSX_OK;
}

static inline int dsx_string_find_cstr(const DsxString* s, const char* needle) {
    int i, j, k;
    if (s == 0 || s->data == 0 || needle == 0) return -1;
    if (needle[0] == '\0') return 0;
    for (i = 0; i < s->size; i++) {
        for (
            j = i, k = 0;
            needle[k] != '\0' && j < s->size && s->data[j] == needle[k];
            j++, k++
        );
        if (needle[k] == '\0') return i;
    }
    return -1;
}

static inline int dsx_string_find_char(const DsxString* s, char ch) {
    int i;
    if (s == 0 || s->data == 0) return -1;
    for (i = 0; i < s->size; i++)
        if (s->data[i] == ch) return i;
    return -1;
}

static inline int dsx_string_starts_with_cstr(
    const DsxString* s, const char* prefix
) {
    int i, n;
    if (s == 0 || s->data == 0 || prefix == 0) return 0;
    n = _dsx_string_cstr_len(prefix);
    if (n > s->size) return 0;
    for (i = 0; i < n; i++)
        if (s->data[i] != prefix[i]) return 0;
    return 1;
}

static inline int dsx_string_ends_with_cstr(
    const DsxString* s, const char* suffix
) {
    int i, n, offset;
    if (s == 0 || s->data == 0 || suffix == 0) return 0;
    n = _dsx_string_cstr_len(suffix);
    if (n > s->size) return 0;
    offset = s->size - n;
    for (i = 0; i < n; i++)
        if (s->data[offset + i] != suffix[i]) return 0;
    return 1;
}

static inline DsxStatus dsx_string_list_init(DsxStringList* list) {
    if (list == 0) return DSX_INVALID;
    list->items = 0;
    list->size = 0;
    list->capacity = 0;
    return DSX_OK;
}

static inline void dsx_string_list_free(DsxStringList* list) {
    int i;
    if (list == 0) return;
    for (i = 0; i < list->size; i++) dsx_string_free(&list->items[i]);
    free(list->items);
    list->items = 0;
    list->size = 0;
    list->capacity = 0;
}

static inline DsxStatus dsx_string_split_char(
    const DsxString* s, char delim, DsxStringList* out
) {
    int start, i;
    DsxStatus status;
    if (s == 0 || s->data == 0 || out == 0 || out->items != 0)
        return DSX_INVALID;
    start = 0;
    for (i = 0; i <= s->size; i++) {
        if (i == s->size || s->data[i] == delim) {
            status = _dsx_string_list_push_n(out, s->data + start, i - start);
            if (status != DSX_OK) return status;
            start = i + 1;
        }
    }
    return DSX_OK;
}

static inline DsxStatus dsx_string_split_cstr(
    const DsxString* s, const char* delim, DsxStringList* out
) {
    int start, i, dlen;
    DsxStatus status;
    if (s == 0 || s->data == 0 || delim == 0 || out == 0 || out->items != 0)
        return DSX_INVALID;
    dlen = _dsx_string_cstr_len(delim);
    if (dlen == 0) return DSX_INVALID;
    start = 0;
    i = 0;
    while (i <= s->size) {
        if (i == s->size
            || (i + dlen <= s->size
                && memcmp(s->data + i, delim, (size_t)dlen) == 0)) {
            status = _dsx_string_list_push_n(out, s->data + start, i - start);
            if (status != DSX_OK) return status;
            i += dlen;
            start = i;
        } else {
            i++;
        }
    }
    return DSX_OK;
}

static inline DsxStatus _dsx_string_vprintf(
    DsxString* s, int append, const char* fmt, va_list args
) {
    va_list copy;
    int needed;
    int old_size;
    DsxStatus status;
    if (s == 0 || s->data == 0 || fmt == 0) return DSX_INVALID;
    va_copy(copy, args);
    needed = vsnprintf(0, 0, fmt, copy);
    va_end(copy);
    if (needed < 0) return DSX_INVALID;
    old_size = append ? s->size : 0;
    status = _dsx_string_grow(s, old_size + needed + 1);
    if (status != DSX_OK) return status;
    vsnprintf(s->data + old_size, (size_t)needed + 1U, fmt, args);
    s->size = old_size + needed;
    s->data[s->size] = '\0';
    return DSX_OK;
}

static inline DsxStatus dsx_string_printf(DsxString* s, const char* fmt, ...) {
    va_list args;
    DsxStatus status;
    va_start(args, fmt);
    status = _dsx_string_vprintf(s, 0, fmt, args);
    va_end(args);
    return status;
}

static inline DsxStatus dsx_string_appendf(DsxString* s, const char* fmt, ...) {
    va_list args;
    DsxStatus status;
    va_start(args, fmt);
    status = _dsx_string_vprintf(s, 1, fmt, args);
    va_end(args);
    return status;
}

static inline int dsx_string_scanf(const DsxString* s, const char* fmt, ...) {
    va_list args;
    int count;
    if (s == 0 || s->data == 0 || fmt == 0) return -1;
    va_start(args, fmt);
    count = vsscanf(s->data, fmt, args);
    va_end(args);
    return count;
}

#endif
