#include "core.h"

int main() {
    core_init();

    log_info("I'll be the roundabout");

    String s = string("The words will make you out 'n' out");

    log_debug("%s", s);

    u32 m       = 0b100101;
    bool b      = 1;
    f32 v[3]    = { 2, 5.2, 4 };

    log_debug("I spend the day your way");

    log_warn("%m %% %b ; %p ; %v $ %[", m, b, &m, v);
}
