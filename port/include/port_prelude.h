/* port/include/port_prelude.h - force-included (-include) into every port
 * translation unit, C and C++. Never part of the GameCube build.
 *
 * What it gives the decompiled sources (written for CodeWarrior on PowerPC):
 *  - the PORT switch,
 *  - the pointer-layout assumption: the port builds as ILP32 (x86-32 first,
 *    ARMv7 on the Vita), so `signed long` is 4 bytes as in dolphin/types.h
 *    (`typedef signed long s32`) and structs keep the GameCube layout,
 *  - endian helpers (GameCube data is big endian, the hosts are little),
 *  - fixed-width gc_* aliases for new port code. The sources keep their own
 *    s32/u32 typedefs (`signed long`), so this header must not define them.
 */
#ifndef PORT_PRELUDE_H
#define PORT_PRELUDE_H

#ifndef PORT
#define PORT 1
#endif

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* C++ has no _Static_assert keyword in g++; include/ig/ig_types.h uses it. */
#ifdef __cplusplus
#ifndef _Static_assert
#define _Static_assert static_assert
#endif
#endif

#if defined(__BYTE_ORDER__) && (__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__)
#define PORT_LITTLE_ENDIAN 1
#else
#define PORT_LITTLE_ENDIAN 0
#endif

/* Fixed-width names for port code (the decomp's s32 is `signed long`). */
typedef uint8_t  gc_u8;
typedef int8_t   gc_s8;
typedef uint16_t gc_u16;
typedef int16_t  gc_s16;
typedef uint32_t gc_u32;
typedef int32_t  gc_s32;
typedef uint64_t gc_u64;
typedef int64_t  gc_s64;
typedef float    gc_f32;
typedef double   gc_f64;
/* A GameCube address as stored in data (0x80000000..0x817FFFFF). */
typedef uint32_t gc_addr_t;

/* --- pointer layout ------------------------------------------------------
 * PORT_HOST_DEV (CMake -DPORT_ARCH=host-dev) is a 64-bit smoke build used
 * only to check that the scaffold compiles and links where the 32-bit
 * toolchain is missing. It does NOT have the GameCube layout and must never
 * be used to judge behaviour. */
#if defined(PORT_HOST_DEV)
#define PORT_ILP32 0
#else
#define PORT_ILP32 1
#ifdef __cplusplus
static_assert(sizeof(void *) == 4, "port: pointers must be 32-bit (build with -m32)");
static_assert(sizeof(long) == 4, "port: dolphin/types.h needs 4-byte long");
#else
_Static_assert(sizeof(void *) == 4, "port: pointers must be 32-bit (build with -m32)");
_Static_assert(sizeof(long) == 4, "port: dolphin/types.h needs 4-byte long");
#endif
#endif

/* --- endian helpers ------------------------------------------------------ */
static inline uint16_t port_bswap16(uint16_t v) { return __builtin_bswap16(v); }
static inline uint32_t port_bswap32(uint32_t v) { return __builtin_bswap32(v); }
static inline uint64_t port_bswap64(uint64_t v) { return __builtin_bswap64(v); }

#if PORT_LITTLE_ENDIAN
#define PORT_BE16(v) port_bswap16(v)
#define PORT_BE32(v) port_bswap32(v)
#define PORT_BE64(v) port_bswap64(v)
#else
#define PORT_BE16(v) (v)
#define PORT_BE32(v) (v)
#define PORT_BE64(v) (v)
#endif

/* After a file read: turn its big-endian words into host words. Passes the
 * read's result through. */
static inline int port_be32_read(int ok, void *p, unsigned n) {
    uint32_t *w = (uint32_t *)p;
    if (ok)
        for (n /= 4; n; n--, w++) *w = PORT_BE32(*w);
    return ok;
}

/* memcpy of big-endian words out of file data. */
static inline void *port_be32_copy(void *dst, const void *src, unsigned n) {
    memcpy(dst, src, n);
    port_be32_read(1, dst, n);
    return dst;
}

/* n host halfwords to big-endian, in place. */
static inline void port_be16_swap(void *p, unsigned n) {
    uint16_t *h = (uint16_t *)p;
    for (; n; n--, h++) *h = PORT_BE16(*h);
}

/* Unaligned big-endian loads and stores (file data, packed structs). */
static inline uint16_t port_load_be16(const void *p) { uint16_t v; memcpy(&v, p, 2); return PORT_BE16(v); }
static inline uint32_t port_load_be32(const void *p) { uint32_t v; memcpy(&v, p, 4); return PORT_BE32(v); }
static inline uint64_t port_load_be64(const void *p) { uint64_t v; memcpy(&v, p, 8); return PORT_BE64(v); }
static inline float    port_load_bef32(const void *p) { uint32_t u = port_load_be32(p); float f; memcpy(&f, &u, 4); return f; }
static inline void port_store_be16(void *p, uint16_t v) { v = PORT_BE16(v); memcpy(p, &v, 2); }
static inline void port_store_be32(void *p, uint32_t v) { v = PORT_BE32(v); memcpy(p, &v, 4); }
static inline void port_store_be64(void *p, uint64_t v) { v = PORT_BE64(v); memcpy(p, &v, 8); }
static inline void port_store_bef32(void *p, float f) { uint32_t u; memcpy(&u, &f, 4); port_store_be32(p, u); }

/* Pointers inside loaded data: on an ILP32 host a pointer field keeps its 4
 * bytes. The loader relocates GameCube addresses to host pointers once at
 * load time (P2); code then uses plain pointers. */
static inline void *port_addr_to_ptr(gc_addr_t a) { return (void *)(uintptr_t)a; }
static inline gc_addr_t port_ptr_to_addr(const void *p) { return (gc_addr_t)(uintptr_t)p; }

/* PowerPC floating-point intrinsics that the decompiled math helpers use
 * (include/fake_tgmath.h, the sqrt approximations). The host has no such
 * instructions; the compiler's builtins give the correctly rounded values. */
#ifdef __cplusplus
extern "C" {   /* some units declare them again, with C linkage */
#endif
static inline double __frsqrte(double x) { return 1.0 / __builtin_sqrt(x); }
static inline float __fmadds(float a, float b, float c) { return __builtin_fmaf(a, b, c); }
static inline float __fabsf(float x) { return __builtin_fabsf(x); }
static inline double __fabs(double x) { return __builtin_fabs(x); }
static inline int __cntlzw(unsigned int x) { return x ? __builtin_clz(x) : 32; }
/* rlwimi: rotate src left, insert it under the PowerPC bit mask mb..me (mb <= me here). */
static inline uint32_t __rlwimi(uint32_t dst, uint32_t src, int sh, int mb, int me)
{
    uint32_t mask = (0xFFFFFFFFu >> mb) & (0xFFFFFFFFu << (31 - me));
    return (dst & ~mask) | (((src << (sh & 31)) | (src >> (-sh & 31))) & mask);
}
#ifdef __cplusplus
}

/* The object itself, with its class hidden from the optimizer, so that a
 * virtual call on it goes through the vtable (gen_port.py, dynamic-call). */
template <class T> static inline T &port_dyn(T &object)
{
    T *p = &object;
    __asm__("" : "+r"(p));
    return *p;
}
#endif

#include "port_fifo.h"

#endif /* PORT_PRELUDE_H */
