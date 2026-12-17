#ifndef CORE_PLATFORM_H
#define CORE_PLATFORM_H

#include <string.h>

#define PLATFORM_WINDOWS        0
#define PLATFORM_LINUX          0
#define PLATFORM_ANDROID        0
#define PLATFORM_MACOS          0

#if defined(_WIN32) || defined(_WIN64)
    #undef  PLATFORM_WINDOWS
    #define PLATFORM_WINDOWS    1
#endif

#if defined(__linux__) && !defined(__ANDROID__)
    #undef  PLATFORM_LINUX
    #define PLATFORM_LINUX      1
#endif

#if defined(__ANDROID__)
    #undef  PLATFORM_ANDROID
    #define PLATFORM_ANDROID    1
#endif

#if defined(__APPLE__) && defined(__MACH__)
    #undef  PLATFORM_MACOS
    #define PLATFORM_MACOS      1
#endif

#define PLATFORM_POSIX (PLATFORM_LINUX || PLATFORM_ANDROID || PLATFORM_MACOS)

#if PLATFORM_WINDOWS
#include <windows.h>
#elif PLATFORM_POSIX
#include <sys/mman.h>
#include <unistd.h>
#include <errno.h>
#endif

char _platform_error_buf[1024];
IN const char* PLATFORM_ERROR_STR() {
    _platform_error_buf[0] = '\0';
#if PLATFORM_WINDOWS
    FormatMessageA(
        FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
        NULL,
        GetLastError(), 0,
        _platform_error_buf, (DWORD)sizeof(_platform_error_buf),
        NULL
    );
#elif PLATFORM_POSIX
    strcpy(_platform_error_buf, strerror(errno));
#endif

    return _platform_error_buf;
}

#endif
