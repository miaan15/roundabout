#ifndef CORE_RUNTIME_IMPL_H
#define CORE_RUNTIME_IMPL_H

#include "runtime.h"

INTERNAL void runtime_init(RuntimeDesc* desc) {
    // string sys params
    string_sys.str_lens[0]          = desc->small_str_len;
    string_sys.str_lens[1]          = desc->big_str_len;
    string_sys.str_lens[2]          = desc->giant_str_len;
    string_sys.temp_str_cap_size    = desc->giant_str_len + 1; // for null-terminator

    string_sys.ring_caps[0]         = desc->small_str_cap;
    string_sys.ring_caps[1]         = desc->big_str_cap;
    string_sys.ring_caps[2]         = desc->giant_str_cap;

    string_sys.ring_heads[0]        = 0;
    string_sys.ring_heads[1]        = 0;
    string_sys.ring_heads[2]        = 0;

    // log sys params
    log_sys.msg_len                 = desc->log_msg_len;
    log_sys.cache_cap               = desc->log_cache_cap;
    log_sys.cache_len               = 0;

    // bufs size
    usize string_sys_buf_size       =   (desc->small_str_len + 1) * desc->small_str_cap
                                      + (desc->big_str_len + 1) * desc->big_str_cap
                                      + (desc->giant_str_len + 1) * desc->giant_str_cap;
    string_sys_buf_size             = (string_sys_buf_size + 1) / 8;

    usize log_cache_msg_buf_size    = (desc->log_msg_len + 1) * desc->log_cache_cap;
    log_cache_msg_buf_size          = (log_cache_msg_buf_size + 1) / 8;
    usize log_cache_level_buf_size  = sizeof(LOG_LEVEL) * desc->log_cache_cap;

    //
    usize total_omni_arena_size = 0;

    total_omni_arena_size = align_up(total_omni_arena_size, MAX_ALIGN);
    total_omni_arena_size += string_sys_buf_size;

    total_omni_arena_size = align_up(total_omni_arena_size, MAX_ALIGN);
    total_omni_arena_size += log_cache_msg_buf_size;

    total_omni_arena_size = align_up(total_omni_arena_size, MAX_ALIGN);
    total_omni_arena_size += log_cache_level_buf_size;

    total_omni_arena_size = align_up(total_omni_arena_size, MAX_ALIGN);
    total_omni_arena_size += desc->omni_arena_size;

    // arena
    arena_init(&omni_arena, total_omni_arena_size);

    // string sys mem
    string_sys.buf          = omni_arena_alloc(string_sys_buf_size);

    // log sys mem
    log_sys.cache_msg_buf   = omni_arena_alloc(log_cache_msg_buf_size);
    log_sys.cache_level_buf = omni_arena_alloc(log_cache_level_buf_size);
}

#endif
