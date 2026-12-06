#ifndef CORE_RUNTIME_IMPL_H
#define CORE_RUNTIME_IMPL_H

#include "runtime.h"
#include "string.h"
#include "string_fmt.h"
#include "log.h"

INTERNAL void runtime_init(RuntimeDesc* desc) {
    arena_init(&omni_arena, desc->omni_arena_size);

    string_sys_init(desc->max_str_size, desc->str_cap);
    string_fmt_sys_init();
}

#endif
