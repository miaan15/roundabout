#ifndef CORE_PATH_H
#define CORE_PATH_H

#include "atomic.h"
#include "def.h"
#include "log.h"
#include "mem.h"
#include "platform.h"
#include "string.h"

#define PATH_SEPARATOR '/'
#if PLATFORM_WINDOWS
#undef PATH_SEPARATOR
#define PATH_SEPARATOR '\\'
#endif

typedef String Path;

typedef struct {
    i32     path_len;
    char*   buf;
    i32     ring_cap;
    i32     ring_head;

    Path    root_path;
} PathRing;

IN bool _path_is_separator(char c) { return c == '/' || c == '\\'; }

IN bool _path_convert_from_string(Path* path, char* buf, usize buf_cap, String str, bool remove_dots) {
    assert(path != NULL);
    assert(buf != NULL);
    assert_valid_buf(buf, buf_cap);
    assert(str.buf != NULL);

    i32 len = 0;

    bool is_just_after_separator    = false;
    for (i32 i = 0; i < str.len; i++) {
        char c      = str.buf[i];
        char next_c = i + 1 < str.len ? str.buf[i + 1] : '\0';

        if (_path_is_separator(c)) {
            // if 2 separators back to back, skip cur
            if (_path_is_separator(next_c)) {
                continue;
            }

            c = PATH_SEPARATOR;

            is_just_after_separator = true;
        } else {
            if (remove_dots && is_just_after_separator && c == '.') {
                // if get "./", which means "stay", skip 2
                if (next_c == '\0' || _path_is_separator(next_c)) {
                    i++;
                    continue;
                }

                // if get "..(/)", which means "back", skip 3 and reverse back a dir_entry
                if (next_c == '.'
                        && (i + 2 >= str.len || _path_is_separator(str.buf[i + 2]))) {
                    i += 2;

                    if (len > 0) {
                        len--;
                        while (len > 0 && !_path_is_separator(buf[len - 1])) { len--; }

                        continue;
                    }
                }
            }

            is_just_after_separator = false;
        }

        if ((usize)len >= buf_cap - 1) { return false; } // not enough space
        buf[len] = c;
        len++;
    }

    if (_path_is_separator(buf[len - 1])) { len--; }
    buf[len] = '\0';

    *path = (Path){ buf, len };

    return true;
}

IN usize path_ring_init(PathRing* ring,
                        void* buf, usize buf_cap, i32 path_len, i32 cap, String root_str) {
    assert(ring != NULL);
    assert(ring->buf == NULL);
    assert(buf != NULL);
    assert_valid_buf(buf, buf_cap);
    assert(path_len > 0);
    assert(cap > 0);

    if (ring == NULL) { return 0; }

    usize path_str_size = path_len + 1;
    usize ring_size     = path_str_size * cap + (root_str.len + 1);
    if (buf_cap < ring_size) { assert(0); return 0; }

    Path root_path = {0};
    if (!_path_convert_from_string(&root_path,
                                   (char*)buf + path_str_size * cap,
                                   root_str.len + 1,
                                   root_str,
                                   true)) {
        log_error("path_ring_init: Path is invalid or not enough space: path = \"%s\"", root_str);
        return 0;
    }

    *ring = (PathRing) {
        .path_len   = path_len,
        .buf        = buf,
        .ring_cap   = cap,
        .ring_head  = 0,
        .root_path  = root_path,
    };

    return ring_size;
}

IN i32 path_ring_get_and_increase_head(PathRing* ring) {
    assert(ring != NULL);
    assert(ring->ring_cap > 0);

    i32 raw_head = atomic_i32_add(&ring->ring_head, 1);
    return raw_head % ring->ring_cap;
}

IN Path path_make(PathRing* ring, Path str) {
    assert(ring != NULL);
    assert(str.buf != NULL);

    i32 idx         = path_ring_get_and_increase_head(ring);
    usize dest_cap  = ring->path_len + 1;
    char* dest      = ring->buf + (idx * dest_cap);

    Path res = {0};
    if (!_path_convert_from_string(&res, dest, dest_cap, str, true)) {
        log_error("path_ring_init: Path is invalid or not enough space: path = \"%s\" -> root", str);
    }

    return res;
}

IN Path path_concat(PathRing* ring, Path a, Path b) {
    assert(ring != NULL);
    assert(a.buf != NULL);
    assert(b.buf != NULL);

    i32 idx         = path_ring_get_and_increase_head(ring);
    usize dest_cap  = ring->path_len + 1;
    char* dest_a    = ring->buf + (idx * dest_cap);

    Path path_a = {0};
    if (!_path_convert_from_string(&path_a, dest_a, dest_cap, a, true)) {
        log_error("path_ring_init: Path is invalid or not enough space: path = \"%s\" -> root", a);
    }

    char* dest_b = dest_a + path_a.len;
    Path path_b = {0};
    if (!_path_convert_from_string(&path_b, dest_b, dest_cap - path_a.len, b, true)) {
        log_error("path_ring_init: Path is invalid or not enough space: path = \"%s\" -> root", b);
    }

    return (Path){ path_a.buf, path_a.len + path_b.len };
}

#endif
