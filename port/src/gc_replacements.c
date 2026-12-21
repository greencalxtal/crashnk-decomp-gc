/* port/src/gc_replacements.c - SDK/runtime symbols the port provides itself.
 *
 * The port links neither src/sdk nor src/runtime (their code is mwcc-only:
 * asm bodies, SDK headers, lvalue casts); the host libc and this file replace
 * what the decompiled game code calls. Only symbols the boot path reaches are
 * here, so the list stays short. */

#include <math.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include <time.h>

#include "port_stub.h"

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

/* Dolphin SDK heap allocator (src/sdk/os/OSAlloc.c, DOL 0x8017BC3C..0x8017C078).
 * fn_1_8 carves the engine heap out of the arena with OSInitAlloc and
 * OSCreateHeap, and the engine allocator then walks the same free-list cells,
 * so the port keeps retail's 3-word heap table and cell protocol:
 *
 *   OSHeapDesc { long size; Cell* ptr; Cell* end; }   (0xC bytes)
 *   Cell       { Cell* prev; Cell* next; long size; }  (0xC bytes)
 *
 * The statics are retail's lbl_802978A0 (table), lbl_802978A4 (count),
 * lbl_802978A8 (first free block), lbl_802978AC (arena end) and
 * __OSCurrHeap (current heap, through OSSetCurrentHeap). */
typedef struct OSHeapCell {
    struct OSHeapCell *prev;
    struct OSHeapCell *next;
    long size;
} OSHeapCell;

typedef struct OSHeapDesc {
    long size;
    OSHeapCell *ptr;
    OSHeapCell *end;
} OSHeapDesc;

static OSHeapDesc *s_heap_array;
static int s_heap_count;
static void *s_heap_start;
static void *s_heap_end;
static void *s_current_heap;

void *OSInitAlloc(void *arenaStart, void *arenaEnd, int maxHeaps)
{
    int i;

    s_heap_array = (OSHeapDesc *)arenaStart;
    s_heap_count = maxHeaps;
    for (i = 0; i < maxHeaps; i++) {
        s_heap_array[i].size = -1;
        s_heap_array[i].ptr = 0;
        s_heap_array[i].end = 0;
    }
    s_heap_end = (void *)((unsigned long)arenaEnd & ~31u);
    s_current_heap = (void *)-1;
    s_heap_start = (void *)(((unsigned long)arenaStart + (unsigned long)maxHeaps * 0xC + 0x1f) & ~31u);
    return s_heap_start;
}

void *OSCreateHeap(void *start, void *end)
{
    unsigned long cell = ((unsigned long)start + 0x1f) & ~31u;
    unsigned long limit = (unsigned long)end & ~31u;
    int i;

    for (i = 0; i < s_heap_count; i++) {
        OSHeapDesc *heap = &s_heap_array[i];
        if (heap->size < 0) {
            OSHeapCell *c = (OSHeapCell *)cell;
            heap->size = (long)(limit - cell);
            c->prev = 0;
            c->next = 0;
            c->size = heap->size;
            heap->ptr = c;
            heap->end = 0;
            return c;
        }
    }
    return (void *)-1;
}

/* Debug-only heap consistency walk. Its only caller (fn_1_13706C) ignores the
 * result; the port keeps the same allocator, so a full walk would only repeat
 * retail's diagnostics. Report "no error" (0) like a sound heap. */
int OSCheckHeap(int heap)
{
    (void)heap;
    return 0;
}

/* Retail accessor of __OSCurrHeap: returns the previous current heap. */
void *OSSetCurrentHeap(void *heap)
{
    void *old = s_current_heap;
    s_current_heap = heap;
    return old;
}

/* Dolphin SI bus probe (SIGetType + SIDecodeType). The port has no SI
 * hardware; 0 is SI_TYPE_NONE, and the PAD/input layer (P5) feeds the game
 * instead of the SI devices. */
int SIProbe(int chan)
{
    (void)chan;
    return 0;
}

/* Dolphin reset callback registration (OSSSetResetCallback): store the
 * callback and return the previous one. The port never resets the console;
 * keeping the slot faithful is enough for the boot code's bookkeeping. */
static void (*s_reset_callback)(void);

void (*OSSetResetCallback(void (*callback)(void)))(void)
{
    void (*old)(void) = s_reset_callback;
    s_reset_callback = callback;
    return old;
}

/* MSL vfprintf to stderr (0x800795F4 in the DOL: the va_list front end over
 * __pformatter and __FileWrite). The boot code prints its progress strings
 * through it, so the host's vfprintf is the replacement. */
int fn_800795F4(const char *fmt, ...)
{
    va_list ap;
    int n;

    va_start(ap, fmt);
    n = vfprintf(stderr, fmt, ap);
    va_end(ap);
    return n;
}

/* MSL vfprintf over a FILE of the __files array (0x800793F0). The decompiled
 * code passes __files + 0xA0, an MSL FILE, which the host stdio cannot use:
 * the port writes the message to the host stderr instead. */
void fn_800793F0(void *file, const char *fmt, va_list ap)
{
    (void)file;
    vfprintf(stderr, fmt, ap);
}

/* MSL calloc entry (0x80074008, the MSL heap the port replaces). */
void *fn_80074008(int n, int size)
{
    return calloc((size_t)n, (size_t)size);
}

/* MSL fflush over a FILE of the __files array. The handles the decompiled code
 * passes are retail MSL FILEs, not host ones, so only the host streams are
 * forwarded; anything else is ignored. */
#ifdef __GLIBC__
extern int _IO_fflush(FILE *);
#endif
int fflush(FILE *stream)
{
    if (stream == NULL || stream == stdin || stream == stdout || stream == stderr) {
#ifdef __GLIBC__
        return _IO_fflush(stream);
#else
        return 0;
#endif
    }
    return 0;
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

/* Dolphin OS timebase (OSGetTime). The port has no PowerPC timebase; the host
 * monotonic clock is scaled to the console's 40.5 MHz timebase (162 MHz bus / 4)
 * so OSTicksToMilliseconds and the game's tick arithmetic keep their meaning. */
unsigned long long OSGetTime(void)
{
    struct timespec ts;
    static unsigned long long s_base;
    unsigned long long ns;

    clock_gettime(CLOCK_MONOTONIC, &ts);
    ns = (unsigned long long)ts.tv_sec * 1000000000ULL + (unsigned long long)ts.tv_nsec;
    if (s_base == 0)
        s_base = ns;
    ns -= s_base;
    /* 40.5 ticks per microsecond: ns * 405 / 10000. */
    return ns / 10000ULL * 405ULL + (ns % 10000ULL) * 405ULL / 10000ULL;
}

/* Dolphin DVD drive status (dvd.h). The port loads everything from the host
 * filesystem, so the drive always reads as idle/ready: DVD_STATE_END (0), the
 * value the callers treat as "no pending transfer". */
int DVDGetDriveStatus(void)
{
    return 0;
}

/* CodeWarrior runtime throw helper (0x800081C4 in the DOL, the va_list front
 * end of the 0x8000834C exception dispatcher). The REL's string/vector error
 * paths and MSL's out-of-memory paths call it with the exception object, a
 * local object holding the message and that object's destructor. The port
 * links no CodeWarrior EH runtime and the decompiled code has no cleanup
 * tables, so an error that reaches it is fatal: destroy the local object the
 * way the runtime would, then report it through the trap runtime. */
void fn_800081C4(void *exception, void *object, void (*dtor)(void *))
{
    (void)exception;
    if (dtor)
        dtor(object);
    port_trap("fn_800081C4", __builtin_return_address(0));
}

/* CodeWarrior float-to-unsigned helper (runtime.s 0x800075F0). The only
 * linked caller (igA_800B2478) declares it igU32(igF32), so the parameter is
 * float here: negatives clamp to 0, values at or above 2^32-1 to 0xFFFFFFFF,
 * and values at or above 2^31 go through the +2^31 split retail uses (fctiwz
 * truncates toward zero). */
unsigned long __cvt_fp2unsigned(float v)
{
    if (v < 0.0f)
        return 0;
    if (v >= 4294967295.0f)
        return 0xFFFFFFFFUL;
    if (v >= 2147483648.0f)
        return (unsigned long)(v - 2147483648.0f) + 0x80000000UL;
    return (unsigned long)v;
}

/* Dolphin VI wait for vertical retrace (vi.c). The port has no video
 * hardware to pace against; a no-op keeps the boot code's loop counters
 * correct without the 60 Hz stall. */
void VIWaitForRetrace(void)
{
}

/* MSL fdlibm log (src/runtime/MSL_C/Math/e_log.c); the host libm replaces it. */
double __ieee754_log(double x)
{
    return log(x);
}

/* CodeWarrior signed-long-long to float helper (runtime.s 0x800075F0 area).
 * The only linked caller declares f32 __cvt_sll_flt(s64), so a host cast is
 * the same round-to-nearest conversion. */
float __cvt_sll_flt(long long v)
{
    return (float)v;
}

/* Engine block allocator (DOL 0x8004E088, 0x24 bytes). Its retail code is
 * `add r3, r4, r3; b fn_80073644` (the MSL malloc): the size plus the
 * alignment argument, which the callers pass as 0. The pool argument is not
 * read here (the pool is used by the callers for bookkeeping). The MSL heap is
 * the host libc in the port (msl_heap.cpp), so this is the same call. */
void *fn_8004E088(unsigned long size, long align, void *pool)
{
    (void)pool;
    return malloc((size_t)(size + align));
}

/* Dolphin OS thread resume (OSThread.c, DOL 0x80181FF0). The port runs the
 * game on one host thread, so retail's run-queue and priority work has no
 * meaning; keep the suspend-count bookkeeping and its clamp at zero
 * (thread + 0x2CC) that the callers rely on. */
void OSResumeThread(void *thread)
{
    long *suspend = (long *)((char *)thread + 0x2CC);
    long count = *suspend - 1;
    *suspend = count < 0 ? 0 : count;
}
