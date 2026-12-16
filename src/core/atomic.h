#ifndef CORE_ATOMIC_H
#define CORE_ATOMIC_H

#include "def.h"

INLINE i32 atomic_i32_add(volatile i32* ptr, i32 val) {
#if defined(__x86_64__) || defined(__i386__)
    __asm__ __volatile__ (
        "lock; xaddl %0, %1"
        : "+r" (val), "+m" (*ptr)
        :
        : "memory", "cc"
    );
    return val;
#elif defined(__aarch64__)
    i32 old, tmp;
    u32 status;
    __asm__ __volatile__ (
        "1: ldaxr %w0, [%3]\n"
        "   add   %w1, %w0, %w4\n"
        "   stlxr %w2, %w1, [%3]\n"
        "   cbnz  %w2, 1b\n"
        : "=&r" (old), "=&r" (tmp), "=&r" (status)
        : "r" (ptr), "r" (val)
        : "memory"
    );
    return old;
#else
    #error "unsupported atomic"
#endif
}

#endif
