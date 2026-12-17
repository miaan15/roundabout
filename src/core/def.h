#ifndef CORE_DEF_H
#define CORE_DEF_H

#include <assert.h>
#include <stdalign.h>
#include <stdarg.h>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <float.h>

//
#define IN      static inline
#define EX      extern
#define IN_VAR  static
#define EX_VAR  extern

// Alias
typedef int8_t      i8;
typedef int16_t     i16;
typedef int32_t     i32;
typedef int64_t     i64;

typedef uint8_t     u8;
typedef uint16_t    u16;
typedef uint32_t    u32;
typedef uint64_t    u64;

typedef size_t      usize;
typedef ptrdiff_t   isize;
typedef uintptr_t   uptr;
typedef intptr_t    iptr;

typedef float       f32;
typedef double      f64;

// Utils
#define min(a, b) ({ \
    __typeof__(a) _a = (a); \
    __typeof__(b) _b = (b); \
    _a < _b ? _a : _b; \
})

#define max(a, b) ({ \
    __typeof__(a) _a = (a); \
    __typeof__(b) _b = (b); \
    _a > _b ? _a : _b; \
})

#endif
