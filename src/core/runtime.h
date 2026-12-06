#ifndef CORE_RUNTIME_H
#define CORE_RUNTIME_H

#include "def.h"
#include "arena.h"

typedef struct {
    usize   omni_arena_size;

    i32     max_str_size;
    i32     str_cap;
} RuntimeDesc;

GLOBAL Arena omni_arena;

#define omni_arena_alloc(size) arena_alloc(&omni_arena, size);

INTERNAL void runtime_init(RuntimeDesc* desc);

#endif
