#ifndef CORE_RUNTIME_H
#define CORE_RUNTIME_H

#include "def.h"
#include "arena.h"
#include "string.h"

typedef struct {
    usize omni_arena_size;

    usize max_str_size;
    usize str_cap;
} RuntimeDesc;

GLOBAL Arena omni_arena;

#define omni_arena_alloc(size) arena_alloc(&omni_arena, size);

INTERNAL void runtime_init(RuntimeDesc *desc) {
    // omni arena
    arena_init(&omni_arena, desc->omni_arena_size);

    // string sys
    string_sys.str_size = desc->max_str_size + 1; // for null-terminator
    string_sys.buf      = omni_arena_alloc(string_sys.str_size * desc->str_cap);
    string_sys.cap      = desc->str_cap;
    string_sys.head     = 0;
}

#endif
