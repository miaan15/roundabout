#include <stdio.h>
#include "core.h"

int main() {
    RuntimeDesc runtime_desc = {
        .omni_arena_size    = 1024,

        .max_str_len        = 1024,
        .str_cap            = 1024,

        .max_log_msg_len    = 1024,
        .log_cache_cap      = 1024,
    };
    runtime_init(&runtime_desc);

    log_info("Ill be the roundabout");

    log_flush();
}
