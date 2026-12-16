#ifndef CORE_H
#define CORE_H

#include "core/arena.h"
#include "core/atomic.h"
#include "core/def.h"
#include "core/log.h"
#include "core/mem.h"
#include "core/string.h"

INTERNAL void core_init() {
    log_init();
}

#endif
