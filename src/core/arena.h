#ifndef CORE_ARENA_H
#define CORE_ARENA_H

#include "mem.h"

#if PLATFORM_WINDOWS
#include <windows.h>
#elif PLATFORM_POSIX
#include <sys/mman.h>
#include <unistd.h>
#endif

typedef struct {
    void    *buf;
    usize   size;
    usize   head;
} Arena;

INTERNAL void arena_init(Arena *a, usize size) {
    assert(a != NULL);
    assert(a->buf == NULL);
    assert(size > 0);

#if PLATFORM_WINDOWS
    SYSTEM_INFO sys_info;
    GetSystemInfo(&sys_info);
    usize pages_size = align_up(size, (usize)sys_info.dwPageSize);

    void *buf = VirtualAlloc(
        NULL,
        pages_size,
        MEM_RESERVE | MEM_COMMIT | MEM_LARGE_PAGES,
        PAGE_READWRITE);
    if (buf == NULL) {
        // TODO log error GetLastError()
        exit(1);
    }

    a->buf = buf;
    a->size = pages_size;
    a->head = 0;
#elif PLATFORM_POSIX
    usize pages_size = align_up(size, (usize)sysconf(_SC_PAGESIZE));

    void *buf = mmap(
        NULL,
        pages_size,
        PROT_READ | PROT_WRITE,
        MAP_PRIVATE | MAP_ANONYMOUS,
        -1,
        0);
    if (buf == MAP_FAILED) {
        // TODO log error errno
        exit(1);
    }

    a->buf = buf;
    a->size = pages_size;
    a->head = 0;
#endif
}

INTERNAL void arena_destroy(Arena *a) {
    assert(a != NULL);
    assert(a->buf != NULL);

#if PLATFORM_WINDOWS
    if (!VirtualFree(a->buf, 0, MEM_RELEASE)) {
        // TODO log error GetLastError()
        exit(1);
    }
#elif PLATFORM_POSIX
    if (munmap(a->buf, a->size) != 0) {
        // TODO log error errno
        exit(1);
    }
#endif

    a->buf = NULL;
    a->size = 0;
    a->head = 0;
}

INTERNAL void arena_reset(Arena *a) {
    assert(a != NULL);
    assert(a->buf != NULL);

    mem_zero(a->buf, a->size);
    a->head = 0;
}

INTERNAL void *arena_alloc(Arena *a, usize size) {
    assert(a != NULL);
    assert(a->buf != NULL);
    assert(size > 0);

    usize align = 16; // alignment of float-128
    usize offset = align_up(a->head, align);
    if (offset + size > a->size) {
        // TODO log error
        assert(0);
        return NULL;
    }

    a->head = offset + size;

    void *res = (char*)a->buf + offset;

    return res;
}

INTERNAL void arena_init_over(Arena *a, void *ptr, usize size) {
    assert(a != NULL);
    assert(ptr != NULL);
    assert(size > 0);
    assert_valid_buf(ptr, size);

    a->buf = ptr;
    a->size = size;
    a->head = 0;
}

#endif
