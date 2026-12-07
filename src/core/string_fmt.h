#ifndef CORE_STRING_FMT_H
#define CORE_STRING_FMT_H

#include "string.h"

// this format is very specific about type, it is not for generic uses at all

INTERNAL i32 string_format_raw_va_list(char* dest, usize dest_size, const char* format, va_list args) {
    assert(format != NULL);
    assert_valid_buf(dest, dest_size);

    i32 dest_len    = 0;
    i32 max_len     = dest_size - 1; // left 1 exceed byte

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

                i32 precision   = (spec == 'f') ? 2 : 8;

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

    assert(dest_len <= dest_size - 1);
    return dest_len;
}

INTERNAL i32 string_format_raw(char* dest, usize dest_size, const char* format, ...) {
    va_list args;
    va_start(args, format);
    i32 len = string_format_raw_va_list(dest, dest_size, format, args);
    va_end(args);

    return len;
}

INTERNAL String string_format(const char* format, ...) {
    assert(format != NULL);

    i32 idx = string_sys.ring_head;
    char* str_ptr = string_sys.buf + (idx * string_sys.str_size);

    va_list args;
    va_start(args, format);
    i32 len = string_format_raw_va_list(str_ptr, string_sys.str_size, format, args);
    va_end(args);

    string_sys.ring_head = (string_sys.ring_head + 1) % string_sys.ring_cap;

    return (String){ str_ptr, len };
}

#endif
