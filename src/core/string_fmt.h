#ifndef CORE_STRING_FMT_H
#define CORE_STRING_FMT_H

#include "string.h"
#include "runtime.h"

typedef void (*StringFmtFunc)(char* out_str_buf, i32* out_str_len,
                              i32 str_max_len,
                              void* data,
                              i32 precision, i32 reserve_0, i32 reserve_1);
typedef struct {
    bool            is_alive;
    char            lookup_primary;
    char            lookup_secondary;
    StringFmtFunc   func;
} StringFmt;

typedef struct {
    StringFmt* buf;
    i32 primary_lookup_len;
    i32 secondary_lookup_len;
} StringFmtSys;

GLOBAL StringFmtSys string_fmt_sys;

GLOBAL const char* string_fmt_secondary_lookup_chars =
    " abcdABCD1234sl"; // must have the ' ' in front

#define STRING_FMT_DECALRE_TABLE(var) \
    StringFmt (*var)[string_fmt_sys.secondary_lookup_len] \
        = (StringFmt (*)[string_fmt_sys.secondary_lookup_len])string_fmt_sys.buf;

INTERNAL void string_fmt_sys_init() {
    string_fmt_sys.primary_lookup_len = ('z' - 'a' + 1) * 2; // a -> z and A -> Z
    string_fmt_sys.secondary_lookup_len = cstring_len(string_fmt_secondary_lookup_chars);

    i32 table_len = string_fmt_sys.primary_lookup_len * string_fmt_sys.secondary_lookup_len;
    string_fmt_sys.buf = omni_arena_alloc(table_len * sizeof(StringFmt));
}

INLINE i32 string_primary_char_idx(char c) {
    if (!('a' < c && c < 'z') && !('A' < c && c < 'Z')) {
        return -1;
    }
    return ('a' < c && c < 'z') ?
             c - 'a'
           : c - 'A' + 'z' + 1;
}

INLINE i32 string_secondary_char_idx(char c) {
    if (c == '\0') { return 0; }
    for (i32 i = 1; i < string_fmt_sys.secondary_lookup_len; i++) {
        if (c == string_fmt_secondary_lookup_chars[i]) {
            return i;
        }
    }
    return -1;
}

INTERNAL void string_fmt_register(const char* lookup_str, StringFmtFunc fmt_func) {
    assert(lookup_str != NULL);
    assert(fmt_func != NULL);

    i32 lookup_len = cstring_len(lookup_str);
    assert(0 < lookup_len && lookup_len <= 2);

    i32 primary_idx = string_primary_char_idx(lookup_str[0]);
    if (primary_idx < 0) {
        // TODO log error invalid primary lookup string
        return;
    }

    // this should = '\0' if lookup string len is < 2
    i32 secondary_idx = string_secondary_char_idx(lookup_str[1]);
    if (secondary_idx < 0) {
        // TODO log error invalid secondary lookup string
        return;
    }

    STRING_FMT_DECALRE_TABLE(string_fmt_table);
    string_fmt_table[primary_idx][secondary_idx] = (StringFmt){
        .is_alive           = true,
        .lookup_primary     = lookup_str[0],
        .lookup_secondary   = lookup_str[1],
        .func               = fmt_func,
    };
}

INLINE i32 string_format_raw(char* dest, usize dest_size, String format, va_list args) {
    assert(format.buf != NULL);
    assert_valid_buf(dest, dest_size);

    STRING_FMT_DECALRE_TABLE(string_fmt_table);

    i32 dest_len = 0;
    i32 args_idx = 0;

    for (i32 i = 0; i < format.len; i++) {
        char c = format.buf[i];

        if (c == '%') {
            if (i == format.len - 1) { break; }
            if (format.buf[i + 1] == '%') {
                dest[dest_len] = c;
                dest_len++;
                if (dest_len >= dest_size - 1) { break; }
                continue;
            }

            char primary = format.buf[i + 1];
            char secondary = format.buf[i + 2];
            i32 primary_idx = string_primary_char_idx(primary);
            i32 secondary_idx = 0;
            if (i < format.len - 2) {
                secondary_idx = string_primary_char_idx(secondary);
            }

            if (string_fmt_table[primary_idx][secondary_idx].is_alive) {
                StringFmtFunc func = string_fmt_table[primary_idx][secondary_idx].func;

                void* data = va_arg(args, void*);

                i32 formated_max_len = dest_size - dest_len - 1;
                char formated_buf[formated_max_len + 1]; // keep 1 exceed char
                i32 formated_len = 0;
                func(formated_buf, &formated_len, formated_max_len, data, 0, 0, 0); // FIXME

                if (formated_len > formated_max_len) {
                    formated_len = formated_max_len;
                }

                dest_len += formated_len;
                if (dest_len >= dest_size - 1) { break; }
            }
        } else {
            dest[dest_len] = c;
            dest_len++;
            if (dest_len >= dest_size - 1) { break; }
        }
    }

    assert(dest_len < dest_size);
    return dest_len;
}

INLINE String string_format(String format, ...) {
    assert(format.buf != NULL);

    i32 idx = string_sys.head;
    char* str_ptr = string_sys.buf + (idx * string_sys.str_size);

    va_list args;
    va_start(args, format);
    i32 len = string_format_raw(str_ptr, string_sys.str_size, format, args);
    va_end(args);

    string_sys.head = (string_sys.head + 1) % string_sys.cap;

    return (String){ str_ptr, len };
}

#endif
