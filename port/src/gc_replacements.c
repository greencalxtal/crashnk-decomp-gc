/* port/src/gc_replacements.c - SDK/runtime symbols the port provides itself.
 *
 * The port links neither src/sdk nor src/runtime (their code is mwcc-only:
 * asm bodies, SDK headers, lvalue casts); the host libc and this file replace
 * what the decompiled game code calls. Only symbols the boot path reaches are
 * here, so the list stays short. */

#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <strings.h>

/* Dolphin SDK arena. One host allocation stands in for the GameCube's MEM1
 * arenas: fn_1_8 (the REL boot entry) carves the engine heap out of it with
 * OSInitAlloc/OSCreateHeap, so lo and hi only have to bound a real block. */
static char *s_arena_lo;
static char *s_arena_hi;

static void arena_init(void)
{
    if (s_arena_lo)
        return;
    size_t size = (size_t)64 << 20; /* the console has 24 MB of MEM1 */
    char *p = (char *)malloc(size);
    if (!p)
        abort();
    s_arena_lo = p;
    s_arena_hi = p + size;
}

void *OSGetArenaLo(void)
{
    arena_init();
    return s_arena_lo;
}

void *OSGetArenaHi(void)
{
    arena_init();
    return s_arena_hi;
}

void OSSetArenaLo(void *lo)
{
    s_arena_lo = (char *)lo;
}

/* Cache maintenance: the host CPU is coherent. DCFlushRange reappeared on the
 * fn_1_4030 path when the DOL unit igA_800B1708 (0x800B1708..0x800B2470) was
 * merged: it calls DCFlushRange after writing display-list buffers. */
void DCInvalidateRange(void *addr, unsigned long nBytes)
{
    (void)addr;
    (void)nBytes;
}

void DCFlushRange(void *addr, unsigned long nBytes)
{
    (void)addr;
    (void)nBytes;
}

void DCStoreRangeNoSync(void *addr, unsigned long nBytes)
{
    (void)addr;
    (void)nBytes;
}

/* CodeWarrior's double-to-unsigned-long-long helper. The only linked caller
 * (src/rel/rel_1db178.cpp) passes the value as a float in f1: on PowerPC the
 * FPU register holds it as a double, but the port's split float/double ABIs
 * (x86-64 SSE, ARM VFP) put a float and a double in different registers, so
 * the parameter has to be float to see what the caller wrote. */
unsigned long long __cvt_dbl_usll(float v)
{
    return (unsigned long long)(double)v;
}

/* fdlibm pow (src/runtime/MSL_C/Math/e_pow.c); the host libm replaces it. */
double __ieee754_pow(double x, double y)
{
    return pow(x, y);
}

/* MSL's case-insensitive string compare (stricmp over __upper_map). The host
 * libc's C-locale strcasecmp is the same ordering. */
int fn_8003D81C(const char *a, const char *b)
{
    return strcasecmp(a, b);
}

/* Dolphin ARAM allocator. The port has no ARAM (audio is the SCE layer, P5);
 * the boot code only checks the return value and then tracks the block
 * itself, so success while a host-side budget lasts is enough. */
static unsigned char s_aram[16 << 20];
static unsigned long s_aram_used;

int fn_80195358(void *base, unsigned long size)
{
    (void)base;
    if (size > sizeof(s_aram) - s_aram_used)
        return 0;
    s_aram_used += size;
    return 1;
}

/* Debugger comm table entry (gDBCommTable.field04). No debugger on the port. */
void fn_80010360(void)
{
}

/* MSL atof(const char*): the string-to-double front end (0x8007CCE8 in the
 * DOL). The host libc parses the same MSL grammar, including the ERANGE
 * clamp the retail keeps, so it is the replacement. */
double fn_8007CCE8(const char *s)
{
    return atof(s);
}

/* MSL strtol(s, NULL, 10) / atoi-shaped front end (0x8007DEFC in the DOL):
 * saturates at INT_MAX/INT_MIN and sets ERANGE, which is what a 32-bit
 * strtol returns here (long is 4 bytes on every ILP32 port target). */
int fn_8007DEFC(const char *s)
{
    return (int)strtol(s, 0, 10);
}

/* Dolphin SDK debug print (OSError.h). The port has no debugger channel:
 * print on the host's standard error like the SDK's own console print. */
void OSReport(const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
}
