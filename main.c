#include "core.h"

int main() {
    RuntimeDesc runtime_desc = {
        .omni_arena_size    = 1 << 10 << 10,

        .small_str_len      = 256 - 1,
        .small_str_cap      = 4096,

        .big_str_len        = 8192 - 1,
        .big_str_cap        = 128,

        .giant_str_len      = (1 << 3 << 10 << 10) - 1,
        .giant_str_cap      = 2,

        .log_msg_len        = 1024 - 1,
        .log_cache_cap      = 128,
    };
    runtime_init(&runtime_desc);

    log_info("Ill be the roundabout");

    String s = string("The words will make you out 'n' out");

    log_debug("%s", s);

    u32     m = 0b100101;
    bool    b = 1;
    f32     v[3] = { 2, 5.2, 4 };

    log_debug("I spend the day your way");

    log_warn("%m %% %b ; %p ; %v $ %[", m, b, &m, v);

    log_flush();
}
