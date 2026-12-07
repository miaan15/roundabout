#ifndef CORE_RUNTIME_IMPL_H
#define CORE_RUNTIME_IMPL_H

#include "runtime.h"
#include "string.h"
#include "string_fmt.h"
#include "log.h"

INTERNAL void runtime_init(RuntimeDesc* desc) {
    arena_init(&omni_arena, desc->omni_arena_size);

    string_sys_init(desc->max_str_len, desc->str_cap);

    log_sys_init(desc->max_log_msg_len, desc->log_cache_cap);
}

INTERNAL void error_crash(const char* msg, ...) {
    va_list args;
    va_start(args, msg);
    log_fmt_va_list(LOG_LEVEL_ERROR, msg, args);
    va_end(args);
    exit(1);
}

#endif
