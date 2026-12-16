#ifndef CORE_STRING_H
#define CORE_STRING_H

#include "def.h"
#include "atomic.h"
#include "mem.h"

// c-string
INLINE i32 cstring_len(const char* cstr) {
    return strlen(cstr);
}

INLINE u64 cstring_as_u64(const char* cstr, i32 idx) {
    assert(cstr != NULL);
    assert(0 <= idx && idx < cstring_len(cstr));

    usize len = cstring_len(cstr);
    usize size = sizeof(u64);
    if (idx + size > len) { size = len - idx; }

    u64 res = 0;
    char* res_dest_ptr = (char*)(&res) + (sizeof(u64) - size);
    mem_copy(res_dest_ptr, &cstr[idx], size);
    return res;
}

INLINE bool cstring_equal(const char* a, const char* b) {
    assert(a != NULL);
    assert(b != NULL);
    return strcmp(a, b) == 0;
}

INLINE void cstring_reset(char* str) {
    assert(str != NULL);
    str[0] = '\0';
}

INLINE void cstring_add(char* dest, usize dest_cap, const char* str) {
    assert(dest != NULL);
    assert(str != NULL);
    assert_valid_buf(dest, dest_cap);

    i32 dest_len = cstring_len(dest);
    i32 str_len = cstring_len(str);
    i32 copy_len = min(str_len, dest_cap - dest_len - 1);

    mem_copy(dest + dest_len, str, copy_len);
    dest[dest_len + copy_len] = '\0';
}

// modern String
typedef struct {
    char*   buf;
    i32     len;
} String;

INLINE String string(const char* cstr) {
    assert(cstr != NULL);
    i32 len = cstring_len(cstr);
    return (String){ (char*)cstr, len };
}

INLINE char string_char(String str, i32 idx) {
    assert(str.buf != NULL);
    assert(0 <= idx && idx < str.len);

    return str.buf[idx];
}

INLINE u64 string_as_u64(String str, i32 idx) {
    assert(str.buf != NULL);
    assert(0 <= idx && idx < str.len);

    usize size = sizeof(u64);
    if (idx + size > str.len) { size = str.len - idx; }

    u64 res = 0;
    char* res_dest_ptr = (char*)(&res) + (sizeof(u64) - size);
    mem_copy(res_dest_ptr, &str.buf[idx], size);
    return res;
}

INLINE bool string_equal(String a, String b) {
    assert(a.buf != NULL);
    assert(b.buf != NULL);
    if (a.len != b.len) return false;
    return mem_equal(a.buf, b.buf, a.len);
}


INLINE void string_reset(String str) {
    assert(str.buf != NULL);
    str.buf[0] = '\0';
    str.len = 0;
}

INTERNAL i32 string_copy(char* dest, usize dest_cap, String str) {
    assert(str.buf != NULL);
    assert_valid_buf(dest, dest_cap);

    i32 dest_len = str.len;
    if (dest_cap > 0 && dest_len > dest_cap - 1) {
        dest_len = dest_cap - 1;
        // warning
        assert(false);
    }
    assert_valid_buf(dest, dest_len);

    mem_copy(dest, str.buf, dest_len + 1);

    assert(dest_len <= dest_cap - 1);
    return dest_len;
}

INTERNAL i32 string_concat(char* dest, usize dest_cap, String a, String b) {
    assert(a.buf != NULL);
    assert(b.buf != NULL);
    assert_valid_buf(dest, dest_cap);

    i32 dest_len = a.len + b.len;
    if (dest_cap > 0 && dest_len > dest_cap - 1) {
        dest_len = dest_cap - 1;
        // warning
        assert(false);
    }
    assert_valid_buf(dest, dest_len);

    mem_copy(dest + 0    , a.buf, a.len);
    mem_copy(dest + a.len, b.buf, b.len);
    dest[dest_len] = '\0';

    assert(dest_len <= dest_cap - 1);
    return dest_len;
}

// string format
// this format is very specific about type,
//   mostly just for my own context so it is not generic at all
INTERNAL i32 string_format_va_list(char* dest, usize dest_cap, const char* format, va_list args) {
    assert(format != NULL);
    assert_valid_buf(dest, dest_cap);

    i32 dest_len    = 0;
    i32 max_len     = dest_cap - 1; // left 1 exceed byte

#define _APPEND_DEST(cstr, len) do { \
    i32 rem = max_len - dest_len; \
    i32 actual_len = ((len) < rem) ? (len) : rem; \
    mem_copy(&dest[dest_len], (cstr), actual_len); \
    dest_len += actual_len; \
    if (dest_len >= max_len) { break; } \
} while (0)

    i32 format_len = cstring_len(format);
    for (i32 i = 0; i < format_len; i++) {
        char c = format[i];

        if (c == '%') {
            if (i + 1 >= format_len) { break; }

            if (format[i + 1] == '%') {
                _APPEND_DEST(&c, 1);
                i++;
                continue;
            }

            char spec = format[i + 1];

            char specstr_buf[128];
            i32 specstr_len = 0;

            switch (spec) {
            // decimal
            case 'd': {
                i32 val = va_arg(args, i32);
                if (val < 0) {
                    specstr_buf[specstr_len++] = '-';
                    val = -val;
                }

                char reversed_buf[16];
                i32 reversed_len = 0;
                do {
                    reversed_buf[reversed_len++] = (val % 10) + '0';
                    val /= 10;
                } while (val > 0);

                while (reversed_len > 0) {
                    specstr_buf[specstr_len++] = reversed_buf[--reversed_len];
                }
            } break;

            // float
            case 'f':
            case 'F': {
                f64 val = va_arg(args, f64);
                if (val < 0) {
                    specstr_buf[specstr_len++] = '-';
                    val = -val;
                }

                i32 precision       = (spec == 'f') ? 2 : 8;

                // round up
                f64 scale           = (spec == 'f') ? 1e2 : 1e8;
                u64 scale_rounded   = (u64)(val * scale + 0.5);
                u64 int_part        = scale_rounded / (u64)scale;
                u64 frac_part       = scale_rounded % (u64)scale;

                char reversed_int_buf[24];
                i32 reversed_int_len = 0;
                do {
                    reversed_int_buf[reversed_int_len++] = (int_part % 10) + '0';
                    int_part /= 10;
                } while (int_part > 0);

                while (reversed_int_len > 0) {
                    specstr_buf[specstr_len++] = reversed_int_buf[--reversed_int_len];
                }

                specstr_buf[specstr_len++] = '.';

                for (i32 p = precision - 1; p >= 0; p--) {
                    specstr_buf[specstr_len + p] = (frac_part % 10) + '0';
                    frac_part /= 10;
                }
                specstr_len += precision;
            } break;

            // bool
            case 'b': {
                bool val = va_arg(args, i32);
                if (val != 0) {
                    mem_copy(specstr_buf, "true", 4);
                    specstr_len = 4;
                } else {
                    mem_copy(specstr_buf, "false", 5);
                    specstr_len = 5;
                }
            } break;

            // mask
            case 'm': {
                u32 mask = va_arg(args, u32);
                for (i32 bit = 31; bit >= 0; bit--) {
                    specstr_buf[specstr_len++] = ((mask >> bit) & 1) ? '1' : '0';
                }
            } break;

            // pointer
            case 'p': {
                usize ptr = (usize)va_arg(args, void*);

                const char* hex = "0123456789abcdef";

                specstr_buf[specstr_len++] = '0';
                specstr_buf[specstr_len++] = 'x';

                for (i32 d = sizeof(void*) * 2 - 1; d >= 0; d--) {
                    specstr_buf[specstr_len++] = hex[(ptr >> (d * 4)) & 0xF];
                }
            } break;

            // string
            case 's': {
                String str = va_arg(args, String);
                if (str.buf == NULL) {
                    _APPEND_DEST("(null)", 6);
                } else {
                    _APPEND_DEST(str.buf, str.len);
                }
                i++;
                continue;
            } break;

            // c-string
            case 'S': {
                const char* str = va_arg(args, const char*);
                if (str == NULL) { str = "(null)"; }
                _APPEND_DEST(str, cstring_len(str));
                i++;
                continue;
            } break;

            // size
            case 'z': {
                usize val = va_arg(args, usize);

                char reversed_buf[24];
                i32 reversed_len = 0;
                do {
                    reversed_buf[reversed_len++] = (val % 10) + '0';
                    val /= 10;
                } while (val > 0);

                while (reversed_len > 0) {
                    specstr_buf[specstr_len++] = reversed_buf[--reversed_len];
                }
            } break;

            // vector, quaternion
            case 'v':
            case 'q': {
                const f32* arr = va_arg(args, const f32*);

                if (arr == NULL) {
                    mem_copy(specstr_buf, "(null)", 6);
                    specstr_len = 6;
                    break;
                }

                i32 count = (spec == 'v') ? 3 : 4;
                for (i32 k = 0; k < count; k++) {
                    if (k > 0) {
                        specstr_buf[specstr_len++] = ',';
                        specstr_buf[specstr_len++] = ' ';
                    }

                    f64 val = (f64)arr[k];
                    if (val < 0) {
                        specstr_buf[specstr_len++] = '-';
                        val = -val;
                    }

                    u64 scale_rounded   = (u64)(val * 1e2 + 0.5);
                    u64 int_part        = scale_rounded / 100;
                    u64 frac_part       = scale_rounded % 100;

                    char reversed_int_buf[24];
                    i32 reversed_int_len = 0;
                    do {
                        reversed_int_buf[reversed_int_len++] = (int_part % 10) + '0';
                        int_part /= 10;
                    } while (int_part > 0);

                    while (reversed_int_len > 0) {
                        specstr_buf[specstr_len++] = reversed_int_buf[--reversed_int_len];
                    }

                    specstr_buf[specstr_len++] = '.';
                    specstr_buf[specstr_len++] = (frac_part / 10) + '0';
                    specstr_buf[specstr_len++] = (frac_part % 10) + '0';
                }
            } break;

            // error
            default: {
                const char* msg = "[unknown \"%";
                i32 msg_len = cstring_len(msg);
                mem_copy(specstr_buf, msg, msg_len);
                specstr_len = msg_len;
                specstr_buf[specstr_len++] = spec;
                specstr_buf[specstr_len++] = '"';
                specstr_buf[specstr_len++] = ']';
            } break;

            }

            _APPEND_DEST(specstr_buf, specstr_len);
            i++;
        } else {
            _APPEND_DEST(&c, 1);
        }
    }

#undef _APPEND_DEST

    dest[dest_len] = '\0';

    assert(dest_len <= dest_cap - 1);
    return dest_len;
}

INTERNAL i32 string_format(char* dest, usize dest_cap, const char* format, ...) {
    va_list args;
    va_start(args, format);
    i32 len = string_format_va_list(dest, dest_cap, format, args);
    va_end(args);

    return len;
}

// StringStore system:
//   stores string in "ring buffer", so its element-string are temporary and has fixed size cap
//   this is suppose to store most of strings since most of strings are temporary anyway
//
//   all string_store utilities are required a StringStore*, that is "where" the data of the produced string will be
typedef struct {
    i32     str_len;
    char*   buf;
    i32     ring_cap;
    i32     ring_head;
} StringStore;

INTERNAL StringStore string_store_make(void* buf, usize buf_cap, i32 str_len, i32 cap) {
    assert(buf != NULL);
    assert_valid_buf(buf, buf_cap);
    assert(str_len > 0);
    assert(cap > 0);

    usize slot_cap   = (usize)str_len + 1;
    usize store_size = slot_cap * (usize)cap;
    if (buf_cap < store_size) {
        store_size = buf_cap;
        // warning
        assert(false);
    }

    i32 ring_cap = (i32)(store_size / slot_cap);
    assert(ring_cap > 0);

    return (StringStore){
        .str_len   = str_len,
        .buf       = (char*)buf,
        .ring_cap  = ring_cap,
        .ring_head = 0,
    };
}

INLINE i32 string_store_get_and_increase_head(StringStore* store) {
    assert(store != NULL);
    assert(store->ring_cap > 0);

    i32 raw_head = atomic_i32_add(&store->ring_head, 1);
    return raw_head % store->ring_cap;
}

INTERNAL String string_store_copy(StringStore* store, String str) {
    assert(store != NULL);
    assert(str.buf != NULL);

    i32   idx      = string_store_get_and_increase_head(store);
    usize dest_cap = (usize)store->str_len + 1;
    char* dest     = store->buf + ((usize)idx * dest_cap);
    i32   dest_len = string_copy(dest, dest_cap, str);

    return (String){ dest, dest_len };
}

INTERNAL String string_store_concat(StringStore* store, String a, String b) {
    assert(store != NULL);
    assert(a.buf != NULL);
    assert(b.buf != NULL);

    i32   idx      = string_store_get_and_increase_head(store);
    usize dest_cap = (usize)store->str_len + 1;
    char* dest     = store->buf + ((usize)idx * dest_cap);
    i32   dest_len = string_concat(dest, dest_cap, a, b);

    return (String){ dest, dest_len };
}

INTERNAL String string_store_format_va_list(StringStore* store, const char* format, va_list args) {
    assert(store != NULL);
    assert(format != NULL);

    i32   idx      = string_store_get_and_increase_head(store);
    usize dest_cap = (usize)store->str_len + 1;
    char* dest     = store->buf + ((usize)idx * dest_cap);
    i32   dest_len = string_format_va_list(dest, dest_cap, format, args);

    return (String){ dest, dest_len };
}

INTERNAL String string_store_format(StringStore* store, const char* format, ...) {
    assert(store != NULL);
    assert(format != NULL);

    va_list args;
    va_start(args, format);
    String res = string_store_format_va_list(store, format, args);
    va_end(args);

    return res;
}

#endif
