/* port/src/gc_replacements.c - SDK/runtime symbols the port provides itself.
 *
 * The port links neither src/sdk nor src/runtime (their code is mwcc-only:
 * asm bodies, SDK headers, lvalue casts); the host libc and this file replace
 * what the decompiled game code calls. Only symbols the boot path reaches are
 * here, so the list stays short. */

#include <math.h>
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

/* Cache maintenance: the host CPU is coherent. */
void DCInvalidateRange(void *addr, unsigned long nBytes)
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
