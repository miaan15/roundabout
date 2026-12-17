#ifndef CORE_H
#define CORE_H

#include "core/arena.h"
#include "core/atomic.h"
#include "core/def.h"
#include "core/file.h"
#include "core/log.h"
#include "core/mem.h"
#include "core/path.h"
#include "core/platform.h"
#include "core/string.h"

IN void core_init() {
    log_init();
}

#endif
