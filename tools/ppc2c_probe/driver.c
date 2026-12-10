/* Same driver for both sides: fill memory with words, call one function with
 * generated arguments, print the result registers and a hash of the memory. */
typedef unsigned int u32;

#define MEM 0x20000000u
#define WORDS 0x4000u
#define STACK 0x30000000u
#define TRIALS 8

#ifdef HOST
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <unistd.h>
#include "ppc_rt.h"
ppc_ctx_t ppc;
u32 g_ppc_sp;
extern void (*const table[])(void);
#else
extern "C" {
void sys_write(int fd, const char *p, int n);
void *sys_mmap(u32 address, u32 size);
void call_fn(const void *code, u32 *r, double *f);
extern const void *const table[];
}
#endif

static u32 state;

static u32 next(void) {
    state = state * 1664525u + 1013904223u;
    return state >> 8;
}

static u32 pointer(void) { return MEM + 0x4000u + (next() % 0x400u) * 16u; }

static u32 word(void) {
    static const u32 floats[8] = {0x3F800000u, 0x40000000u, 0x3F000000u, 0xBF800000u,
                                  0x41200000u, 0x00000000u, 0x42F6E979u, 0xC0490FDBu};
    u32 k = next() % 5u;
    if (k < 2) return floats[next() % 8u];
    if (k < 4) return (next() % 4u) * 4u;
    return pointer();
}

static char *hex(char *out, u32 v) {
    int i;
    for (i = 0; i < 8; i++) out[i] = "0123456789abcdef"[(v >> (28 - 4 * i)) & 15];
    out[8] = ' ';
    return out + 9;
}

/* x86 and PowerPC produce different default NaNs */
static u32 canon(u32 v) { return (v & 0x7FFFFFFFu) == 0x7FC00000u ? 0x7FC00000u : v; }

static int number(const char *s) {
    int v = 0;
    while (*s) v = v * 10 + (*s++ - '0');
    return v;
}

int main(int argc, char **argv) {
    int fn, trial;
    volatile u32 *mem;
    (void)argc;
    fn = number(argv[1]);
#ifdef HOST
    if (mmap((void *)(uintptr_t)MEM, WORDS * 4, 3, 0x32, -1, 0) == MAP_FAILED) return 2;
    if (mmap((void *)(uintptr_t)STACK, 0x20000, 3, 0x32, -1, 0) == MAP_FAILED) return 2;
#else
    sys_mmap(MEM, WORDS * 4);
#endif
    mem = (volatile u32 *)MEM;
    for (trial = number(argv[2]); trial < TRIALS; trial++) {
        u32 r[6];
        double f[4];
        u32 i, hash = 2166136261u;
        union { double d; u32 w[2]; } ret;
        char line[64], *p = line;
        state = (u32)fn * 7919u + (u32)trial * 104729u + 1u;
        for (i = 0; i < WORDS; i++) mem[i] = word();
        for (i = 0; i < 6; i++)
            r[i] = (i == 0 || (next() & 1) || trial == 0) ? pointer() : (next() % 4u) * 4u;
        for (i = 0; i < 4; i++) {
            static const double values[6] = {1.0, 0.5, -2.0, 0.0, 100.0, 3.25};
            f[i] = values[next() % 6u];
        }
#ifdef HOST
        for (i = 0; i < 32; i++) ppc.r[i] = 0, ppc.f[i] = 0;
        for (i = 0; i < 6; i++) ppc.r[3 + i] = r[i];
        for (i = 0; i < 4; i++) ppc.f[1 + i] = f[i];
        ppc.r[1] = STACK + 0x10000;
        table[fn]();
        r[0] = ppc.r[3];
        ret.d = (double)(float)ppc.f[1];
        {
            u32 t = ret.w[0];
            ret.w[0] = ret.w[1];
            ret.w[1] = t;
        }
#else
        call_fn(table[fn], r, f);
        ret.d = (double)(float)f[0];
#endif
        for (i = 0; i < WORDS; i++) hash = (hash ^ canon(mem[i])) * 16777619u;
        if (ret.d != ret.d) ret.w[0] = 0x7FF80000u, ret.w[1] = 0;
        p = hex(p, (u32)trial);
        p = hex(p, r[0]);
        p = hex(p, ret.w[0]);
        p = hex(p, ret.w[1]);
        p = hex(p, hash);
        *p++ = '\n';
#ifdef HOST
        if (write(1, line, p - line) < 0) return 2;
#else
        sys_write(1, line, (int)(p - line));
#endif
    }
    return 0;
}
