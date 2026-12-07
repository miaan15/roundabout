#ifndef CORE_STRING_H
#define CORE_STRING_H

#include "def.h"
#include "mem.h"
#include "runtime.h"

// C-String utils
INLINE i32 cstring_len(const char* cstr) {
    return strlen(cstr);
}

INLINE u64 cstring_get_64(const char* cstr, i32 idx) {
    assert(cstr != NULL);
    assert(0 <= idx && idx < cstring_len(cstr));

    usize len = cstring_len(cstr);
    usize size = sizeof(u64);
    if (idx + size > len) { size = len - idx; }

    u64 res = 0;
    char* res_dest_ptr = (char*)(&res) + (sizeof(u64) - size);
    mem_copy(&res_dest_ptr, &cstr[idx], size);
    return res;
}

INLINE bool cstring_equal(const char* a, const char* b) {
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
    char*   buf;
    i32     len;
} String;

typedef struct {
    usize   str_size;
    char*   buf;
    i32     ring_cap;
    i32     ring_head;
} StringSys;
// aside from static string, all strings are treated as temporary
//   all strings are allocated from this 'ring buffer'
//   all strings' length MUST BE < .str_size and there should not be > .cap strings at the same time

GLOBAL StringSys string_sys;

INTERNAL void string_sys_init(i32 max_str_len, i32 cap) {
    string_sys.str_size     = max_str_len + 1; // 1 exceed byte for null-terminator
    string_sys.buf          = omni_arena_alloc(cap * string_sys.str_size);
    string_sys.ring_cap     = cap;
    string_sys.ring_head    = 0;
}

// string() is the only function that create String in place,
// without allocate in to string_sys
INLINE String string(const char* cstr) {
    assert(cstr != NULL);
    i32 len = cstring_len(cstr);
    return (String){ (char*)cstr, len };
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

    u64 res = 0;
    char* res_dest_ptr = (char*)(&res) + (sizeof(u64) - size);
    mem_copy(&res_dest_ptr, &str.buf[idx], size);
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

INTERNAL i32 string_copy_raw(char* dest, usize dest_size, String str) {
    assert(str.buf != NULL);
    assert_valid_buf(dest, dest_size);

    i32 dest_len = str.len;
    if (dest_size > 0 && dest_len > dest_size - 1) {
        // TODO log warn
        dest_len = dest_size - 1;
    }
    assert_valid_buf(dest, dest_len);

    mem_copy(dest, str.buf, dest_len + 1);

    assert(dest_len <= dest_size - 1);
    return dest_len;
}

INTERNAL i32 string_concat_raw(char* dest, usize dest_size, String a, String b) {
    assert(a.buf != NULL);
    assert(b.buf != NULL);
    assert_valid_buf(dest, dest_size);

    i32 dest_len = a.len + b.len;
    if (dest_size > 0 && dest_len > dest_size - 1) {
        // TODO log warn
        dest_len = dest_size - 1;
    }
    assert_valid_buf(dest, dest_len);

    mem_copy(dest + 0    , a.buf, a.len);
    mem_copy(dest + a.len, b.buf, b.len);
    dest[dest_len] = '\0';

    assert(dest_len <= dest_size - 1);
    return dest_len;
}

INTERNAL String string_copy(String str) {
    assert(str.buf != NULL);

    i32 idx = string_sys.ring_head;
    char* str_ptr = string_sys.buf + (idx * string_sys.str_size);

    i32 len = string_copy_raw(str_ptr, string_sys.str_size, str);

    string_sys.ring_head = (string_sys.ring_head + 1) % string_sys.ring_cap;

    return (String){ str_ptr, len };
}

INTERNAL String string_concat(String a, String b) {
    assert(a.buf != NULL);
    assert(b.buf != NULL);

    i32 idx = string_sys.ring_head;
    char* str_ptr = string_sys.buf + (idx * string_sys.str_size);

    i32 len = string_concat_raw(str_ptr, string_sys.str_size, a, b);

    string_sys.ring_head = (string_sys.ring_head + 1) % string_sys.ring_cap;

    return (String){ str_ptr, len };
}

#endif
