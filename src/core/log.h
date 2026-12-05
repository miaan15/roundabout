#ifndef CORE_LOG_H
#define CORE_LOG_H

#include "def.h"
#include "mem.h"
#include "string.h"

typedef enum {
    LOG_LEVEL_UNKHOWN = 0,
    LOG_LEVEL_TRACE,
    LOG_LEVEL_DEBUG,
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARN,
    LOG_LEVEL_ERROR,
} LOG_LEVEL;

typedef struct {
    usize       msg_size;
    char        *msgs_buf;
    LOG_LEVEL   *levels_buf;
    i32         cap;
    i32         len;
} LogSys;

GLOBAL LogSys log_sys;

// log_sys init is handled in runtime.h

INLINE const char *LOG_LEVEL_STR(LOG_LEVEL level) {
    switch (level) {
    case LOG_LEVEL_TRACE:   return "\033[36mTRACE\033[0m";
    case LOG_LEVEL_DEBUG:   return "\033[34mDEBUG\033[0m";
    case LOG_LEVEL_INFO:    return "\033[32mINFO\033[0m";
    case LOG_LEVEL_WARN:    return "\033[33mWARN\033[0m";
    case LOG_LEVEL_ERROR:   return "\033[31mERROR\033[0m";
    default:                return "UNKNOWN";
    }
}

INTERNAL void log_flush() {

}

INTERNAL void log_raw(LOG_LEVEL level, String msg) {
    assert(msg.buf != NULL);

    i32 idx = log_sys.len;
    char *msg_str_buf = log_sys.msgs_buf + (idx * log_sys.msg_size);

    log_sys.levels_buf[idx] = level;
    mem_copy(msg_str_buf, &msg.buf, msg.len);

    log_sys.len++;
}

#endif
