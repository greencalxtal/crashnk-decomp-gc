/* port/src/port_runtime.c - trap runtime for the generated stubs, and the few
 * symbols the port provides itself in place of the CodeWarrior/MSL runtime. */
#define _GNU_SOURCE
#include "port_stub.h"

#include <setjmp.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* The host arms the data-guard pages with mprotect() and reports a fault
 * through a SA_SIGINFO handler. The Vita's newlib has no sys/mman.h/mprotect,
 * no sigjmp_buf and no SA_SIGINFO, and SCE memory blocks are allocated with
 * their access rights up front, so there the guard is simply not armed (the
 * stub stays readable zero-filled memory, as with PORT_NO_DATA_GUARD=1 on the
 * host) and stage unwinding uses plain setjmp/longjmp. */
#if defined(PORT_VITA)
typedef jmp_buf port_jmp_buf;
#define port_setjmp(b) setjmp(b)
#define port_longjmp(b, v) longjmp(b, v)
#else
#include <sys/mman.h>
#include <ucontext.h>
#include <execinfo.h>
typedef sigjmp_buf port_jmp_buf;
#define port_setjmp(b) sigsetjmp(b, 1)
#define port_longjmp(b, v) siglongjmp(b, v)
#endif

#define MAX_TRAPS 4096

static port_trap_mode g_mode = PORT_TRAP_ABORT;
static int g_mode_from_env;
static port_jmp_buf *g_guard;
static const char *g_blocker;
static const char *g_names[MAX_TRAPS];
static size_t g_count;
static size_t g_calls; /* every stub call, including repeats of one stub */
static size_t g_stage_start; /* first trap of the running port_guard() stage */

static void load_env_mode(void)
{
    if (g_mode_from_env)
        return;
    g_mode_from_env = 1;
    const char *e = getenv("PORT_TRAP");
    if (!e)
        return;
    if (!strcmp(e, "stage"))
        g_mode = PORT_TRAP_STAGE;
    else if (!strcmp(e, "continue"))
        g_mode = PORT_TRAP_CONTINUE;
    else if (!strcmp(e, "abort"))
        g_mode = PORT_TRAP_ABORT;
    else
        fprintf(stderr, "port: PORT_TRAP=%s ignored (abort|stage|continue)\n", e);
}

void port_trap_set_mode(port_trap_mode mode)
{
    g_mode_from_env = 1; /* an explicit call wins over the environment */
    g_mode = mode;
}

port_trap_mode port_trap_get_mode(void)
{
    load_env_mode();
    return g_mode;
}

static int remember(const char *name)
{
    for (size_t i = 0; i < g_count; i++)
        if (g_names[i] == name || !strcmp(g_names[i], name))
            return 0;
    if (g_count < MAX_TRAPS)
        g_names[g_count++] = name;
    return 1;
}

size_t port_trap_count(void) { return g_count; }
size_t port_trap_calls(void) { return g_calls; }
const char *port_trap_name(size_t i) { return i < g_count ? g_names[i] : NULL; }
const char *port_last_blocker(void) { return g_blocker; }

void port_trap(const char *symbol, void *caller)
{
    load_env_mode();
    g_calls++;
    int first = remember(symbol);
    if (g_mode == PORT_TRAP_CONTINUE) {
        if (first)
            fprintf(stderr, "port: [trap #%zu] %s (called from %p), continuing\n", g_count, symbol, caller);
        return;
    }
    fprintf(stderr, "port: TRAP: %s is not decompiled yet (called from %p)\n", symbol, caller);
    fflush(stderr);
    if (g_mode == PORT_TRAP_STAGE && g_guard) {
        g_blocker = symbol;
        port_longjmp(*g_guard, 1);
    }
    abort();
}

enum { STAGE_DONE = 2 };

void port_stage_done(void)
{
    port_longjmp(*g_guard, STAGE_DONE);
}

int port_guard(void (*fn)(void *), void *arg)
{
    port_jmp_buf jb;
    port_jmp_buf *prev = g_guard;
    g_blocker = NULL;
    g_stage_start = g_count;
    int unwound = port_setjmp(jb);
    if (unwound) {
        g_guard = prev;
        return unwound != STAGE_DONE;
    }
    g_guard = &jb;
    fn(arg);
    g_guard = prev;
    return 0;
}

/* --- data stubs ----------------------------------------------------------- */

#if !defined(PORT_VITA)
static const port_data_stub *find_data_stub(const void *addr)
{
    for (size_t i = 0; i < port_data_stub_count; i++) {
        const port_data_stub *s = &port_data_stubs[i];
        if (!s->name)
            continue;
        if ((const char *)addr >= (const char *)s->addr && (const char *)addr < (const char *)s->addr + s->span)
            return s;
    }
    return NULL;
}

/* The faulting instruction pointer, from the signal context, so the report can
 * be symbolized (addr2line/nm) against the port binary. Registers differ per
 * host architecture; the ILP32 targets are the ones this has to help. The
 * gregs indices are REG_RIP (16) and REG_EIP (14): the REG_* names need
 * _GNU_SOURCE before the first system header, and the force-included prelude
 * has already included them. */
static void *fault_pc(void *ctx)
{
#if defined(__x86_64__)
    return (void *)(uintptr_t)((ucontext_t *)ctx)->uc_mcontext.gregs[16];
#elif defined(__i386__)
    return (void *)(uintptr_t)((ucontext_t *)ctx)->uc_mcontext.gregs[14];
#elif defined(__arm__)
    return (void *)(uintptr_t)((ucontext_t *)ctx)->uc_mcontext.arm_pc;
#else
    (void)ctx;
    return NULL;
#endif
}

static void on_segv(int sig, siginfo_t *info, void *ctx)
{
    void *pc = fault_pc(ctx);
#if defined(__x86_64__)
    const greg_t *g = ((ucontext_t *)ctx)->uc_mcontext.gregs;
    /* glibc order: R8 R9 R10 R11 R12 R13 R14 R15 RDI RSI RBP RBX RDX RAX RCX RSP RIP */
    fprintf(stderr, "port: registers rax %p rbx %p rcx %p rdx %p rsi %p rdi %p rsp %p rbp %p\n",
            (void *)g[13], (void *)g[11], (void *)g[14], (void *)g[12], (void *)g[9],
            (void *)g[8], (void *)g[15], (void *)g[10]);
#elif defined(__i386__)
    const greg_t *g = ((ucontext_t *)ctx)->uc_mcontext.gregs;
    /* glibc order: GS FS ES DS EDI ESI EBP ESP EBX EDX ECX EAX TRAPNO ERR EIP ... */
    fprintf(stderr, "port: registers eax %p ebx %p ecx %p edx %p esi %p edi %p esp %p ebp %p\n",
            (void *)g[11], (void *)g[8], (void *)g[10], (void *)g[9], (void *)g[5],
            (void *)g[4], (void *)g[7], (void *)g[6]);
    extern char __executable_start[], etext[];
    const uintptr_t *sp = (const uintptr_t *)g[7];
    fputs("port: maybe called from", stderr);
    for (int i = 0, shown = 0; i < 512 && shown < 16; i++)
        if (sp[i] > (uintptr_t)__executable_start && sp[i] < (uintptr_t)etext) {
            fprintf(stderr, " 0x%lx", (unsigned long)sp[i]);
            shown++;
        }
    fputc('\n', stderr);
#elif defined(__arm__)
    /* backtrace() finds no frames here without unwind tables, so list what looks
     * like a return address on the stack: candidates, some are stale. */
    const mcontext_t *m = &((ucontext_t *)ctx)->uc_mcontext;
    extern char __executable_start[], etext[];
    uintptr_t base = (uintptr_t)__executable_start;
    fprintf(stderr, "port: registers r0 0x%lx r1 0x%lx r2 0x%lx r3 0x%lx r4 0x%lx r5 0x%lx r6 0x%lx r7 0x%lx sp 0x%lx\nport: maybe called from 0x%lx",
            m->arm_r0, m->arm_r1, m->arm_r2, m->arm_r3, m->arm_r4, m->arm_r5, m->arm_r6, m->arm_r7,
            m->arm_sp, m->arm_lr);
    const unsigned long *sp = (const unsigned long *)m->arm_sp;
    for (int i = 0, shown = 0; i < 512 && shown < 16; i++)
        if ((sp[i] & 1) && sp[i] > base && sp[i] < (uintptr_t)etext) {
            fprintf(stderr, " 0x%lx", sp[i]);
            shown++;
        }
    fputc('\n', stderr);
#endif
    int survey = g_guard && port_trap_get_mode() == PORT_TRAP_CONTINUE;
    const port_data_stub *s = find_data_stub(info->si_addr);
    /* The return-address chain from the fault, so a crash can be symbolized
     * with addr2line when no debugger is available. Not async-signal-safe in
     * theory (it walks .eh_frame); it is a diagnostic of a dying process. */
    {
        void *frames[32];
        int n = backtrace(frames, 32);
        fputs("port: backtrace (symbolize with addr2line -e <binary> -f -C):\n", stderr);
        backtrace_symbols_fd(frames, n, 2);
    }
    if (s) {
        fprintf(stderr, "port: TRAP: data %s (offset 0x%lx) is not provided yet\n", s->name,
                (unsigned long)((const char *)info->si_addr - (const char *)s->addr));
        fflush(stderr);
        if ((port_trap_get_mode() == PORT_TRAP_STAGE || survey) && g_guard) {
            remember(s->name);
            g_blocker = s->name;
            /* the faulting page stays PROT_NONE; unblock the signal and unwind */
            port_longjmp(*g_guard, 1);
        }
        abort();
    }
    /* Survey mode lets a stub return an unusable value and keeps going: the
     * fault is the end of this stage's chain, not a bug of the port. Report the
     * last stub of the stage and unwind to port_guard(). */
    if (survey) {
        const char *last = g_count > g_stage_start ? g_names[g_count - 1] : NULL;
        fprintf(stderr, "port: [survey] signal %d at %p (pc %p) after %s, stopping this stage\n", sig,
                info->si_addr, pc, last ? last : "(no stub)");
        fflush(stderr);
        g_blocker = last ? last : "fatal signal";
        port_longjmp(*g_guard, 1);
    }
    fprintf(stderr, "port: fatal signal %d at %p (pc %p, not a data stub)\n", sig, info->si_addr, pc);
    fflush(stderr);
    signal(sig, SIG_DFL);
    raise(sig);
}
#endif /* !PORT_VITA */

/* Early constructor: runs before the static initializers of the decompiled
 * units, so a static initializer reading a missing symbol is caught. */
__attribute__((constructor(101))) void port_data_guard_install(void)
{
    static int done;
    if (done)
        return;
    done = 1;
#if defined(PORT_VITA)
    /* Nothing to arm: no mprotect() and no SA_SIGINFO handler on the Vita. */
#else
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_sigaction = on_segv;
    sa.sa_flags = SA_SIGINFO | SA_NODEFER;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGSEGV, &sa, NULL);
    sigaction(SIGBUS, &sa, NULL);
    const char *off = getenv("PORT_NO_DATA_GUARD");
    if (off && *off == '1')
        return;
    for (size_t i = 0; i < port_data_stub_count; i++) {
        const port_data_stub *s = &port_data_stubs[i];
        if (s->name)
            mprotect(s->addr, s->span, PROT_NONE);
    }
#endif
}

/* --- symbols the port provides in place of the MSL/CodeWarrior runtime ------ */

/* MSL <float.h> reads FLT_EPSILON/FLT_MAX/FLT_MIN through int arrays (see
 * include/rel/float_statics.h); almost every REL unit's static initializer
 * copies them, so they must exist before main. Values: IEEE single. */
int __float_epsilon[1] = {0x34000000}; /* FLT_EPSILON = 2^-23 */
int __float_max[1] = {0x7F7FFFFF};     /* FLT_MAX */
int __float_min[1] = {0x00800000};     /* FLT_MIN */
