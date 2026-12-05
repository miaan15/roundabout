#ifndef CORE_STRING_H
#define CORE_STRING_H

#include "runtime.h"

// C-String utils
// FIXME need more optimize
INLINE i32 cstring_len(const char *cstr) {
    return strlen(cstr);
}

INLINE u64 cstring_get_64(const char *cstr, i32 idx) {
    assert(cstr != NULL);
    assert(0 <= idx && idx < cstring_len(cstr));

    usize len = cstring_len(cstr);
    usize size = sizeof(u64);
    if (idx + size > len) { size = len - idx; }

    u64 res;
    mem_copy(&res, &cstr[idx], sizeof(u64));
    return res;
}

INLINE bool cstring_equal(const char *a, const char *b) {
    assert(a != NULL);
    assert(b != NULL);

    i32 len_a = cstring_len(a);
    i32 len_b = cstring_len(b);
    if (len_a != len_b) { return false; }

    for (i32 i = 0; i < len_a; i += sizeof(u64)) {
        if (cstring_get_64(a, i) != cstring_get_64(b, i)) {
            return false;
        }
    }
    return true;
}

// Modern String
typedef struct {
    char    *buf;
    i32     len;
} String;

typedef struct {
    usize   string_size;
    char    *buf;
    i32     cap;
    i32     head;
} StringSys;

typedef struct {
    usize   string_size;
    i32     cap;
} StringSysDesc;

GLOBAL StringSys string_sys;

INTERNAL void string_sys_init(StringSysDesc *desc) {
    string_sys.string_size  = desc->string_size + 1; // for null-terminator
    string_sys.buf          = omni_arena_alloc((desc->string_size + 1) * desc->cap);
    string_sys.cap          = desc->cap;
    string_sys.head         = 0;
}

INTERNAL String string_new(const char *cstr) {
    // if cstr == NULL, then it will just create an empty string
    // since cstring_len(NULL) will return 0, all logics should be all fine
    i32 len = cstring_len(cstr);
    if (len > string_sys.string_size - 1) {
        len = string_sys.string_size - 1;
    }

    i32 idx = string_sys.head;
    char *string_buf = string_sys.buf + (idx * string_sys.string_size);

    mem_copy(string_buf, cstr, len);
    string_buf[len] = '\0';

    string_sys.head = (string_sys.head + 1) % string_sys.cap;

    return (String){ string_buf, len };
}

INTERNAL String string_copy(String str) {
    assert(str.buf != NULL);

    i32 idx = string_sys.head;
    char *string_buf = string_sys.buf + (idx * string_sys.string_size);

    mem_copy(string_buf, str.buf, str.len + 1);

    string_sys.head = (string_sys.head + 1) % string_sys.cap;

    return (String){ string_buf, str.len };
}

INTERNAL String string_concat(String a, String b) {
    assert(a.buf != NULL);
    assert(b.buf != NULL);

    i32 idx = string_sys.head;
    char *string_buf = string_sys.buf + (idx * string_sys.string_size);

    mem_copy(string_buf + 0    , a.buf, a.len);
    mem_copy(string_buf + a.len, b.buf, b.len);
    string_buf[a.len + b.len] = '\0';

    string_sys.head = (string_sys.head + 1) % string_sys.cap;

    return (String){ string_buf, a.len + b.len };
}

INLINE char string_get(String str, i32 idx) {
    assert(str.buf != NULL);
    assert(0 <= idx && idx < str.len);

    return str.buf[idx];
}

INLINE u64 string_get_64(String str, i32 idx) {
    assert(str.buf != NULL);
    assert(0 <= idx && idx + sizeof(u64) - 1 < str.len);

    usize size = sizeof(u64);
    if (idx + size > str.len) { size = str.len - idx; }

    u64 res;
    mem_copy(&res, &str.buf[idx], sizeof(u64));
    return res;
}

INLINE bool string_equal(String a, String b) {
    assert(a.buf != NULL);
    assert(b.buf != NULL);

    if (a.len != b.len) { return false; }

    for (i32 i = 0; i < a.len; i += sizeof(u64)) {
        if (string_get_64(a, i) != string_get_64(b, i)) {
            return false;
        }
    }
    return true;
}

#endif
