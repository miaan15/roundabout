#include "core.h"

int main() {
    RuntimeDesc runtime_desc = {
        .omni_arena_size    = 321786321,

        .max_str_len        = 1024,
        .str_cap            = 1024,

        .max_log_msg_len    = 1024,
        .log_cache_cap      = 1024,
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
