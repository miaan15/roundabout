#ifndef mem_h
#define mem_h

#include "def.h"

#include <string.h>

#define KB(x) ((usize)(x) * 1024ULL)
#define MB(x) (KB(x) * 1024ULL)
#define GB(x) (MB(x) * 1024ULL)

#define align_up(x, align)   (((x) + ((align) - 1)) & ~((align) - 1))
#define align_down(x, align) ((x) & ~((align) - 1))

#define ASSERT_VALID_BUF(buf, size) \
    assert(((volatile char *)ptr)[size - 1] == ((volatile char *)ptr)[size - 1]);

inline void mem_set(void *buf, char val, usize size) {
    memset(buf, val, size);
}

inline void mem_zero(void *buf, usize size) {
    mem_set(buf, 0, size);
}

inline void mem_copy(void *restrict to, const void *restrict from, size_t size) {
    memcpy(to, from, size);
}

#define swap(a, b) do { \
    typeof(a) _tmp = (a); \
    (a) = (b); \
    (b) = _tmp; \
} while (0)

#endif
