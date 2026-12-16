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

#define LOG_MSG_MAX_LEN 512

typedef struct {
    FILE**  streams;
    i32     stream_num;

    char    out_strs[4][LOG_MSG_MAX_LEN];
    i32     out_strs_head;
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

GLOBAL FILE*    _log_default_streams[1];
GLOBAL LogSink  log_default_sink;
#define LOG_DEFAULT_SINK (&log_default_sink)

INTERNAL void log_init() {
    _log_default_streams[0] = stdout;

    log_default_sink = (LogSink){
        .streams        = _log_default_streams,
        .stream_num     = 1,
        .out_strs_head  = 0,
    };
}

INLINE char* _log_get_out_str_ptr(LogSink* sink) {
    i32 raw_head = atomic_i32_add(&sink->out_strs_head, 1);
    return sink->out_strs[raw_head % 4];
}

INTERNAL void log_sink_va_list(LogSink* sink, LOG_LEVEL level, const char* format, va_list args) {
    assert(sink != NULL);
    assert(sink->streams != NULL);
    assert_valid_buf(sink->streams, sink->stream_num);
    assert(format != NULL);

    char* out_str = _log_get_out_str_ptr(sink);

    cstring_reset(out_str);
    cstring_add(out_str, LOG_MSG_MAX_LEN, LOG_LEVEL_HEADER_STR(level));

    i32 msg_len = string_format_va_list(out_str + LOG_LEVEL_HEADER_STR_LEN,
                                        LOG_MSG_MAX_LEN - LOG_LEVEL_HEADER_STR_LEN,
                                        format, args);

    i32 total_len = LOG_LEVEL_HEADER_STR_LEN + msg_len; // not include '\n'
    out_str[total_len]     = '\n';
    out_str[total_len + 1] = '\0';

    //
    for (i32 i = 0; i < sink->stream_num; i++) {
        fwrite(out_str, 1, total_len + 1, sink->streams[i]);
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
