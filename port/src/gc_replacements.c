/* port/src/gc_replacements.c - SDK/runtime symbols the port provides itself.
 *
 * The port links neither src/sdk (except OSAlloc.c) nor src/runtime (mwcc-only:
 * asm bodies, SDK headers, lvalue casts); the host libc and this file replace
 * what the decompiled game code calls. Only symbols the boot path reaches are
 * here, so the list stays short. */

#include <math.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

void DCStoreRange(void *addr, unsigned long nBytes)
{
    (void)addr;
    (void)nBytes;
}

void DCStoreRangeNoSync(void *addr, unsigned long nBytes)
{
    (void)addr;
    (void)nBytes;
}

/* Dolphin SI bus probe (SIGetType + SIDecodeType). The port has no SI
 * hardware: a standard controller (SI_TYPE_GC) sits in port 1, matching
 * PADRead below; the other ports are empty. */
int SIProbe(int chan)
{
    return chan == 0 ? 0x09000000 : 0;
}

/* OSGetResetButtonState (src/sdk/os/OSReset.c): a host has no reset button. */
int fn_80180584(void)
{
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

/* 64-bit runtime helpers of mwcc. The console returns 0 for a division by
 * zero; ARM and x86 would trap or call the host's handler. */
long long __div2i(long long a, long long b)
{
    return b ? a / b : 0;
}

unsigned long long __div2u(unsigned long long a, unsigned long long b)
{
    return b ? a / b : 0;
}

double __cvt_sll_dbl(long long v)
{
    return (double)v;
}

/* fdlibm pow (src/runtime/MSL_C/Math/e_pow.c); the host libm replaces it. */
double __ieee754_pow(double x, double y)
{
    return pow(x, y);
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
/* PORT_VCLOCK=1 (test runs): the clock only moves with the video retraces (675000
 * ticks each, 1/60 s) and with alarm waits, so a run is the same on every host. */
static unsigned long long s_vclock;
static int vclock_on(void)
{
    static int on = -1;
    if (on < 0)
        on = getenv("PORT_VCLOCK") != 0;
    return on;
}

void port_vclock_advance_to(unsigned long long ticks)
{
    if (ticks > s_vclock)
        s_vclock = ticks;
}

unsigned long long OSGetTime(void)
{
    struct timespec ts;
    static unsigned long long s_base;
    unsigned long long ns;

    if (vclock_on())
        return s_vclock;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    ns = (unsigned long long)ts.tv_sec * 1000000000ULL + (unsigned long long)ts.tv_nsec;
    if (s_base == 0)
        s_base = ns;
    ns -= s_base;
    /* 40.5 ticks per microsecond: ns * 405 / 10000. */
    return ns / 10000ULL * 405ULL + (ns % 10000ULL) * 405ULL / 10000ULL;
}

/* The low word of the timebase. */
unsigned int OSGetTick(void)
{
    return (unsigned int)OSGetTime();
}

/* The GBA link library: no link cable on the host. */
void fn_801966B8(void)
{
}

/* Controllers (dolphin/pad.h).
 * shortcut: one pad in port 1, idle unless PORT_PAD scripts it, until the port reads the host's input. */
typedef struct { unsigned short button; signed char stick[4]; unsigned char analog[4]; signed char err; } PortPad;

/* PORT_PAD="read:buttons,..." scripts port 1 for unattended runs: the hex
 * button mask is held for 8 reads starting at that read. */
static unsigned short port_pad_script(void)
{
    static unsigned long reads;
    const char *s = getenv("PORT_PAD");
    unsigned short held = 0;

    reads++;
    while (s && *s) {
        char *end;
        unsigned long at = strtoul(s, &end, 10);
        unsigned long mask = *end == ':' ? strtoul(end + 1, &end, 16) : 0;
        if (reads >= at && reads < at + 8)
            held |= mask;
        s = *end == ',' ? end + 1 : 0;
    }
    return held;
}

int PADInit(void)
{
    return 1;
}

unsigned int PADRead(PortPad *pads)
{
    int i;

    memset(pads, 0, 4 * sizeof(*pads));
    for (i = 1; i < 4; i++)
        pads[i].err = -1; /* PAD_ERR_NO_CONTROLLER */
    pads[0].button = port_pad_script();
    return 0x80000000u; /* PAD_CHAN0_BIT */
}

int PADReset(unsigned int mask)
{
    (void)mask;
    return 1;
}

/* The steering wheel (tail of src/sdk/sdk_80086020.cpp): none is connected. */
int SIResetSteeringAsync(int chan, void (*done)(int, int))
{
    (void)chan;
    (void)done;
    return 0;
}

int SIReadSteering(int chan, signed char *packet)
{
    (void)chan;
    if (packet)
        packet[8] = -1; /* its error byte: no controller */
    return -1;
}

void *fn_800865D4(void *callback)
{
    (void)callback;
    return 0;
}

void PADControlMotor(int chan, unsigned int command)
{
    (void)chan;
    (void)command;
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
 * correct without the 60 Hz stall. --frames N ends the run here. */
unsigned long port_frames_left;

void port_card_poll(void); /* os_host.cpp: queued CARD callbacks */
void port_gx_picture(void); /* gx_host.cpp: PORT_GX_DUMP */

void VIWaitForRetrace(void)
{
    if (vclock_on())
        s_vclock += 675000ULL; /* 40.5 MHz / 60 */
    port_card_poll();
    port_gx_picture();
    if (port_frames_left && !--port_frames_left)
        port_stage_done();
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

/* MSL qsort (src/runtime/MSL_C/printf_fmt.c, DOL 0x8007B464): a heap sort. Not
 * the host's qsort, which would leave equal elements in another order. */
static void swap_bytes(char *a, char *b, int size)
{
    while (size-- > 0) {
        char t = *a;
        *a++ = *b;
        *b++ = t;
    }
}

void fn_8007B464(void *array, unsigned int count, int size, int (*cmp)(void *, void *))
{
    char *base = (char *)array - size; /* elements count from 1 */
    unsigned int i = count / 2 + 1;
    unsigned int n = count;

    if (count < 2)
        return;
    for (;;) {
        unsigned int parent, child;
        if (i > 1) {
            i--;
        } else {
            swap_bytes(base + size, base + n * size, size);
            if (--n == 1)
                return;
        }
        for (parent = i; (child = 2 * parent) <= n; parent = child) {
            if (child < n && cmp(base + child * size, base + (child + 1) * size) < 0)
                child++;
            if (cmp(base + parent * size, base + child * size) >= 0)
                break;
            swap_bytes(base + parent * size, base + child * size, size);
        }
    }
}

/* bsearch */
void *fn_80077A34(const void *key, const void *base, unsigned int count, unsigned int size,
                  int (*cmp)(const void *, const void *))
{
    if (!key || !base || !count || !size || !cmp)
        return NULL;
    return bsearch(key, base, count, size, cmp);
}

/* --- ARAM: the GameCube's 16 MB of sound memory --------------------------- */
/* shortcut: plain host memory and a synchronous copy; becomes real voice storage when AX plays sound. */

typedef struct PortArqRequest {
    struct PortArqRequest *next;
    unsigned int owner, type, priority, source, dest, length;
    void (*callback)(unsigned long);
} PortArqRequest;

static unsigned char s_aram[16 * 1024 * 1024];
static unsigned int s_aram_top;
static unsigned int *s_aram_blocks;

unsigned int ARInit(unsigned int *blocks, unsigned int count)
{
    (void)count;
    if (s_aram_top == 0) {
        s_aram_top = 0x4000;    /* the SDK keeps the first 16 KB */
        s_aram_blocks = blocks;
    }
    return 0x4000;
}

void ARReset(void)
{
    s_aram_top = 0;
}

unsigned int ARAlloc(unsigned int length)
{
    unsigned int at = s_aram_top;
    s_aram_top += length;
    *s_aram_blocks++ = length;
    return at;
}

unsigned int ARFree(unsigned int *length)
{
    unsigned int n = *--s_aram_blocks;
    if (length)
        *length = n;
    return s_aram_top -= n;
}

void ARQInit(void)
{
}

void fn_80177CC0(void)          /* ARQReset */
{
}

void ARQPostRequest(PortArqRequest *r, unsigned int owner, unsigned int type, unsigned int priority,
                    unsigned int source, unsigned int dest, unsigned int length, void (*callback)(unsigned long))
{
    unsigned int aram = type == 0 ? dest : source;      /* 0: main memory to ARAM */
    *r = (PortArqRequest){0, owner, type, priority, source, dest, length, callback};
    if (aram > sizeof(s_aram) || length > sizeof(s_aram) - aram) {
        fprintf(stderr, "port: ARAM transfer out of range: 0x%x + 0x%x\n", aram, length);
        abort();
    }
    if (type == 0)
        memcpy(s_aram + aram, (const void *)(uintptr_t)source, length);
    else
        memcpy((void *)(uintptr_t)dest, s_aram + aram, length);
    if (callback)
        callback((unsigned long)(uintptr_t)r);
}

/* CodeWarrior's exception tables of a module: the host compiler has its own. */
int __register_fragment(void *info, char *toc)
{
    (void)info;
    (void)toc;
    return 0;
}
