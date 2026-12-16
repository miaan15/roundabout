#ifndef CORE_LOG_H
#define CORE_LOG_H

#include "def.h"
#include "string.h"
#include <stdio.h>

typedef enum {
    LOG_LEVEL_NONE = 0,
    LOG_LEVEL_TRACE,
    LOG_LEVEL_DEBUG,
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARN,
    LOG_LEVEL_ERROR,
} LOG_LEVEL;

#define LOG_MSG_MAX_LEN     2048
#define LOG_SINK_RING_SIZE  512
typedef struct {
    FILE**  streams;
    i32     stream_num;

    char    ring_buf[LOG_SINK_RING_SIZE];
    i32     ring_head;
} LogSink;

INLINE const char* LOG_LEVEL_HEADER_STR(LOG_LEVEL level) {
    switch (level) {
    case LOG_LEVEL_TRACE:   return "[\033[36mTRACE\033[0m] ";
    case LOG_LEVEL_DEBUG:   return "[\033[34mDEBUG\033[0m] ";
    case LOG_LEVEL_INFO:    return "[\033[32mINFO\033[0m]  ";
    case LOG_LEVEL_WARN:    return "[\033[33mWARN\033[0m]  ";
    case LOG_LEVEL_ERROR:   return "[\033[31mERROR\033[0m] ";
    default:                return "";
    }
}
#define LOG_LEVEL_HEADER_STR_LEN (cstring_len(LOG_LEVEL_HEADER_STR(LOG_LEVEL_INFO)))

GLOBAL char _log_scratch_msg_buf[LOG_MSG_MAX_LEN];

GLOBAL FILE*    _log_default_streams[1];
GLOBAL LogSink  log_default_sink;
#define LOG_DEFAULT_SINK (&log_default_sink)

INTERNAL void log_init() {
    _log_default_streams[0] = stdout;

    log_default_sink = (LogSink){
        .streams    = _log_default_streams,
        .stream_num = 1,
        .ring_head  = 0,
    };
}

INTERNAL void _log_sink_ring_add(LogSink* sink, const char* str) {
    // FIXME this is just bruce force
    for (i32 i = 0; str[i] != '\0'; i++) {
        char c = str[i];
        sink->ring_buf[sink->ring_head] = c;
        sink->ring_head++;
    }
}

INTERNAL void log_sink_va_list(LogSink* sink, LOG_LEVEL level, const char* format, va_list args) {
    assert(sink != NULL);
    assert(sink->streams != NULL);
    assert_valid_buf(sink->streams, sink->stream_num);
    assert(format != NULL);

    cstring_reset(_log_scratch_msg_buf);
    cstring_add(_log_scratch_msg_buf, LOG_MSG_MAX_LEN, LOG_LEVEL_HEADER_STR(level));

    i32 msg_len = string_format_va_list(_log_scratch_msg_buf + LOG_LEVEL_HEADER_STR_LEN,
                                        LOG_MSG_MAX_LEN - LOG_LEVEL_HEADER_STR_LEN,
                                        format, args);

    i32 total_len = LOG_LEVEL_HEADER_STR_LEN + msg_len; // not include '\n'
    _log_scratch_msg_buf[total_len]     = '\n';
    _log_scratch_msg_buf[total_len + 1] = '\0';

    //
    _log_sink_ring_add(sink, _log_scratch_msg_buf);

    //
    for (i32 i = 0; i < sink->stream_num; i++) {
        fwrite(_log_scratch_msg_buf, 1, total_len + 1, sink->streams[i]);
    }
}

INLINE void log_sink_trace(LogSink* sink, const char* format, ...) {
    va_list args;
    va_start(args, format);
    log_sink_va_list(sink, LOG_LEVEL_TRACE, format, args);
    va_end(args);
}

INLINE void log_sink_debug(LogSink* sink, const char* format, ...) {
    va_list args;
    va_start(args, format);
    log_sink_va_list(sink, LOG_LEVEL_DEBUG, format, args);
    va_end(args);
}

INLINE void log_sink_info(LogSink* sink, const char* format, ...) {
    va_list args;
    va_start(args, format);
    log_sink_va_list(sink, LOG_LEVEL_INFO, format, args);
    va_end(args);
}

INLINE void log_sink_warn(LogSink* sink, const char* format, ...) {
    va_list args;
    va_start(args, format);
    log_sink_va_list(sink, LOG_LEVEL_WARN, format, args);
    va_end(args);
}

INLINE void log_sink_error(LogSink* sink, const char* format, ...) {
    va_list args;
    va_start(args, format);
    log_sink_va_list(sink, LOG_LEVEL_ERROR, format, args);
    va_end(args);
}

INLINE void log_trace(const char* format, ...) {
    va_list args;
    va_start(args, format);
    log_sink_va_list(LOG_DEFAULT_SINK, LOG_LEVEL_TRACE, format, args);
    va_end(args);
}

INLINE void log_debug(const char* format, ...) {
    va_list args;
    va_start(args, format);
    log_sink_va_list(LOG_DEFAULT_SINK, LOG_LEVEL_DEBUG, format, args);
    va_end(args);
}

INLINE void log_info(const char* format, ...) {
    va_list args;
    va_start(args, format);
    log_sink_va_list(LOG_DEFAULT_SINK, LOG_LEVEL_INFO, format, args);
    va_end(args);
}

INLINE void log_warn(const char* format, ...) {
    va_list args;
    va_start(args, format);
    log_sink_va_list(LOG_DEFAULT_SINK, LOG_LEVEL_WARN, format, args);
    va_end(args);
}

INLINE void log_error(const char* format, ...) {
    va_list args;
    va_start(args, format);
    log_sink_va_list(LOG_DEFAULT_SINK, LOG_LEVEL_ERROR, format, args);
    va_end(args);
}

#endif
