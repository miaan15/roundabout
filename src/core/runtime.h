#ifndef CORE_RUNTIME_H
#define CORE_RUNTIME_H

#include "def.h"
#include "arena.h"

typedef struct {
    usize omni_arena_size;
} RuntimeDesc;

GLOBAL Arena omni_arena;

INTERNAL void runtime_init(RuntimeDesc *desc) {
    arena_init(&omni_arena, desc->omni_arena_size);
}

#define omni_arena_alloc(size) arena_alloc(&omni_arena, size);

#endif
