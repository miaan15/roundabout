#ifndef CORE_STRING_H
#define CORE_STRING_H

#include "def.h"
#include "mem.h"

// C-String utils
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
    usize   str_size;
    char    *buf;
    i32     cap;
    i32     head;
} StringSys;

GLOBAL StringSys string_sys;

// string_sys init is handled in runtime.h

// string() is the only function that create String in place,
// without touching the string_sys's memory
INLINE String string(const char *cstr) {
    assert(cstr != NULL);
    i32 len = cstring_len(cstr);
    return (String){ (char *)cstr, len };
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

INLINE i32 string_copy_raw(char *dest, usize dest_size, String str) {
    assert(str.buf != NULL);
    assert_valid_buf(dest, dest_size);

    i32 len = str.len;
    if (dest_size > 0 && len > dest_size - 1) {
        // TODO log warn
        len = dest_size - 1;
    }
    assert_valid_buf(dest, len);

    mem_copy(dest, str.buf, len + 1);

    return len;
}

INLINE i32 string_concat_raw(char *dest, usize dest_size, String a, String b) {
    assert(a.buf != NULL);
    assert(b.buf != NULL);
    assert_valid_buf(dest, dest_size);

    i32 len = a.len + b.len;
    if (dest_size > 0 && len > dest_size - 1) {
        // TODO log warn
        len = dest_size - 1;
    }
    assert_valid_buf(dest, len);

    mem_copy(dest + 0    , a.buf, a.len);
    mem_copy(dest + a.len, b.buf, b.len);
    dest[len] = '\0';

    return len;
}

INLINE i32 string_format_raw(char *dest, usize dest_size, String format, va_list args) {
    assert(format.buf != NULL);
    assert_valid_buf(dest, dest_size);

    // FIXME

    i32 len = 0; // FIXME
    if (dest_size > 0 && len > dest_size - 1) {
        // TODO log warn
        len = dest_size - 1;
    }
    assert_valid_buf(dest, len);

    return 0; // FIXME
}

INTERNAL String string_copy(String str) {
    assert(str.buf != NULL);

    i32 idx = string_sys.head;
    char *str_buf = string_sys.buf + (idx * string_sys.str_size);

    i32 len = string_copy_raw(str_buf, string_sys.str_size, str);

    string_sys.head = (string_sys.head + 1) % string_sys.cap;

    return (String){ str_buf, len };
}

INTERNAL String string_concat(String a, String b) {
    assert(a.buf != NULL);
    assert(b.buf != NULL);

    i32 idx = string_sys.head;
    char *str_buf = string_sys.buf + (idx * string_sys.str_size);

    i32 len = string_concat_raw(str_buf, string_sys.str_size, a, b);

    string_sys.head = (string_sys.head + 1) % string_sys.cap;

    return (String){ str_buf, len };
}

INTERNAL String string_format(String format, ...) {
    assert(format.buf != NULL);

    i32 idx = string_sys.head;
    char *str_buf = string_sys.buf + (idx * string_sys.str_size);

    va_list args;
    va_start(args, format);
    i32 len = string_format_raw(str_buf, string_sys.str_size, format, args);
    va_end(args);

    string_sys.head = (string_sys.head + 1) % string_sys.cap;

    return (String){ str_buf, len };
}

#endif
