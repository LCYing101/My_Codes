#include <stdio.h>
#include <strutils.h>

#include "../../include/dsx/strutils.h"

static int failures = 0;

#define CHECK(expr)                                                 \
    do {                                                            \
        if (!(expr)) {                                              \
            printf("FAIL: %s:%d: %s\n", __FILE__, __LINE__, #expr); \
            failures++;                                             \
        }                                                           \
    } while (0)

static void test_lifecycle(void) {
    DsxString s;
    DsxString n;

    CHECK(dsx_string_init(&s) == DSX_OK);
    CHECK(dsx_string_empty(&s));
    CHECK(dsx_string_size(&s) == 0);
    CHECK(strcmp(dsx_string_c_str(&s), "") == 0);
    CHECK(dsx_string_reserve(&s, 32) == DSX_OK);
    CHECK(s.capacity >= 32);
    dsx_string_free(&s);
    dsx_string_free(&s);

    CHECK(dsx_string_from_cstr(&s, "hello") == DSX_OK);
    CHECK(dsx_string_size(&s) == 5);
    CHECK(strcmp(dsx_string_c_str(&s), "hello") == 0);
    dsx_string_free(&s);

    CHECK(dsx_string_from_n(&n, "abcXYZ", 3) == DSX_OK);
    CHECK(strcmp(dsx_string_c_str(&n), "abc") == 0);
    dsx_string_clear(&n);
    CHECK(dsx_string_empty(&n));
    dsx_string_free(&n);
}

static void test_indexing_and_mutation(void) {
    DsxString s;
    char ch = '\0';

    CHECK(dsx_string_from_cstr(&s, "abc") == DSX_OK);
    CHECK(dsx_string_at(&s, 1, &ch) == DSX_OK);
    CHECK(ch == 'b');
    CHECK(dsx_string_set(&s, 1, 'X') == DSX_OK);
    CHECK(strcmp(dsx_string_c_str(&s), "aXc") == 0);
    CHECK(dsx_string_push_back(&s, '!') == DSX_OK);
    CHECK(strcmp(dsx_string_c_str(&s), "aXc!") == 0);
    CHECK(dsx_string_pop_back(&s, &ch) == DSX_OK);
    CHECK(ch == '!');
    CHECK(strcmp(dsx_string_c_str(&s), "aXc") == 0);
    CHECK(dsx_string_at(&s, 3, &ch) == DSX_INVALID);
    dsx_string_clear(&s);
    CHECK(dsx_string_pop_back(&s, &ch) == DSX_EMPTY);
    dsx_string_free(&s);
}

static void test_assignment_concat_slice_reverse(void) {
    DsxString a, b, c, sub;

    CHECK(dsx_string_from_cstr(&a, "hello") == DSX_OK);
    CHECK(dsx_string_from_cstr(&b, " world") == DSX_OK);
    CHECK(dsx_string_append_cstr(&a, "!") == DSX_OK);
    CHECK(strcmp(dsx_string_c_str(&a), "hello!") == 0);
    CHECK(dsx_string_assign_cstr(&a, "hello") == DSX_OK);
    CHECK(dsx_string_append(&a, &b) == DSX_OK);
    CHECK(strcmp(dsx_string_c_str(&a), "hello world") == 0);
    CHECK(dsx_string_concat(&a, &b, &c) == DSX_OK);
    CHECK(strcmp(dsx_string_c_str(&c), "hello world world") == 0);
    CHECK(dsx_string_slice(&c, 6, 5, &sub) == DSX_OK);
    CHECK(strcmp(dsx_string_c_str(&sub), "world") == 0);
    CHECK(dsx_string_reverse(&sub) == DSX_OK);
    CHECK(strcmp(dsx_string_c_str(&sub), "dlrow") == 0);
    CHECK(dsx_string_slice(&c, -1, 2, &sub) == DSX_INVALID);

    dsx_string_free(&a);
    dsx_string_free(&b);
    dsx_string_free(&c);
    dsx_string_free(&sub);
}

static void test_search(void) {
    DsxString s;

    CHECK(dsx_string_from_cstr(&s, "hello world") == DSX_OK);
    CHECK(dsx_string_find_cstr(&s, "lo") == 3);
    CHECK(dsx_string_find_cstr(&s, "missing") == -1);
    CHECK(dsx_string_find_char(&s, 'w') == 6);
    CHECK(dsx_string_find_char(&s, 'z') == -1);
    CHECK(dsx_string_starts_with_cstr(&s, "hell"));
    CHECK(!dsx_string_starts_with_cstr(&s, "world"));
    CHECK(dsx_string_ends_with_cstr(&s, "world"));
    CHECK(!dsx_string_ends_with_cstr(&s, "hello"));
    dsx_string_free(&s);
}

static void test_split(void) {
    DsxString s;
    DsxString t;
    DsxStringList parts;
    DsxStringList words;

    CHECK(dsx_string_from_cstr(&s, "a,,b") == DSX_OK);
    CHECK(dsx_string_list_init(&parts) == DSX_OK);
    CHECK(dsx_string_split_char(&s, ',', &parts) == DSX_OK);
    CHECK(parts.size == 3);
    CHECK(strcmp(dsx_string_c_str(&parts.items[0]), "a") == 0);
    CHECK(strcmp(dsx_string_c_str(&parts.items[1]), "") == 0);
    CHECK(strcmp(dsx_string_c_str(&parts.items[2]), "b") == 0);
    dsx_string_list_free(&parts);
    dsx_string_free(&s);

    CHECK(dsx_string_from_cstr(&t, "one--two--") == DSX_OK);
    CHECK(dsx_string_list_init(&words) == DSX_OK);
    CHECK(dsx_string_split_cstr(&t, "--", &words) == DSX_OK);
    CHECK(words.size == 3);
    CHECK(strcmp(dsx_string_c_str(&words.items[0]), "one") == 0);
    CHECK(strcmp(dsx_string_c_str(&words.items[1]), "two") == 0);
    CHECK(strcmp(dsx_string_c_str(&words.items[2]), "") == 0);
    dsx_string_list_free(&words);
    dsx_string_free(&t);
}

static void test_formatting(void) {
    DsxString s;
    int value = 0;
    char label[16];

    CHECK(dsx_string_init(&s) == DSX_OK);
    CHECK(dsx_string_printf(&s, "score=%d", 95) == DSX_OK);
    CHECK(strcmp(dsx_string_c_str(&s), "score=95") == 0);
    CHECK(dsx_string_scanf(&s, "%15[^=]=%d", label, &value) == 2);
    CHECK(strcmp(label, "score") == 0);
    CHECK(value == 95);
    CHECK(dsx_string_appendf(&s, ",rank=%d", 1) == DSX_OK);
    CHECK(strcmp(dsx_string_c_str(&s), "score=95,rank=1") == 0);
    CHECK(dsx_string_printf(&s, 0) == DSX_INVALID);
    CHECK(dsx_string_scanf(&s, 0) == -1);
    dsx_string_free(&s);
}

int main(void) {
    test_lifecycle();
    test_indexing_and_mutation();
    test_assignment_concat_slice_reverse();
    test_search();
    test_split();
    test_formatting();
    return failures == 0 ? 0 : 1;
}
