/* diffcheck harness: runs the functions of one image under qemu-ppc and prints
 * a trace per trial (external calls, indirect calls, faults, return registers
 * and every changed memory word). The same harness runs the retail image and
 * ours; run.py compares the traces. Image format: see image.py.
 *
 *   harness <world.img> <unit.img> <seeds> <first-function> <last-function> <timeout-ms> <max-stub-calls> [lenient]
 *
 * lenient: a load from an unmapped address reads 0 instead of stopping the trial.
 */
typedef unsigned int u32;
typedef unsigned char u8;

extern "C" {
int sys(int number, u32 a, u32 b, u32 c, u32 d, u32 e);
int call_fn(u32 entry, void* regs);
void trial_abort(void);
void stub_entry(void);
extern u32 g_harness_sp;
}

#define SYS_EXIT 1
#define SYS_READ 3
#define SYS_WRITE 4
#define SYS_OPEN 5
#define SYS_CLOSE 6
#define SYS_MMAP 90
#define SYS_SETITIMER 104
#define SYS_RT_SIGACTION 173
#define SYS_SIGALTSTACK 185

#define FILE_AREA 0x50000000u
#define FILE_SIZE 0x01000000u
#define SHADOW_AREA 0x58000000u
#define ALTSTACK 0x5F000000u
#define STACK_LO 0x30000000u
#define ALTSTACK_SIZE 0x10000u

u32 g_harness_sp;

/* ---- output ---------------------------------------------------------- */

static char s_out[8192];
static int s_used;

static volatile int s_flushing; /* the timer must not abort a half-written buffer */

static void flush(void) {
    int done = 0;
    s_flushing = 1;
    while (done < s_used) {
        int n = sys(SYS_WRITE, 1, (u32)(s_out + done), s_used - done, 0, 0);
        if (n > 0)
            done += n;
        else if (n != -4) /* EINTR */
            break;
    }
    s_used = 0;
    s_flushing = 0;
}

static void putc_(char c) {
    if (s_used == (int)sizeof(s_out))
        flush();
    s_out[s_used++] = c;
    /* flush between lines: the handler can only drop an unfinished line that is still buffered */
    if (c == '\n' && s_used > (int)sizeof(s_out) - 512)
        flush();
}

static void puts_(const char* s) {
    while (*s)
        putc_(*s++);
}

static void hex(u32 v) {
    int i;
    putc_(' ');
    for (i = 0; i < 8; i++)
        putc_("0123456789abcdef"[(v >> (28 - 4 * i)) & 15]);
}

static void hexd(double d) {
    union { double d; u32 w[2]; } u;
    u.d = d;
    hex(u.w[0]);
    putc_(':'); /* "hi:lo" */
    {
        int i;
        for (i = 0; i < 8; i++)
            putc_("0123456789abcdef"[(u.w[1] >> (28 - 4 * i)) & 15]);
    }
}

static void die(const char* message) {
    puts_("! ");
    puts_(message);
    putc_('\n');
    flush();
    sys(SYS_EXIT, 2, 0, 0, 0, 0);
}

static u32 number(const char* s) {
    u32 v = 0;
    int neg = 0;
    if (*s == '-')
        neg = 1, s++;
    while (*s >= '0' && *s <= '9')
        v = v * 10 + (u32)(*s++ - '0');
    return neg ? (u32)-(int)v : v;
}

/* ---- image ----------------------------------------------------------- */

#define MAX_BLOCKS 256
#define MAX_STUBS 4096
#define MAX_FUNCS 1024
#define MAX_CODE 16

typedef struct {
    u32 addr, size, mode, flags;
    const u8* data; /* mode 0: initial bytes */
    u8* shadow;     /* trial start contents of watched blocks */
} Block;

#define MODE_STATIC 0
#define MODE_RANDOM 1
#define MODE_ZERO 2
#define FLAG_WATCH 1
#define FLAG_RESET 2 /* reset every trial, not compared */
#define FLAG_PATCH 4 /* initial bytes over a block already loaded */

static Block s_blocks[MAX_BLOCKS];
static int s_nblocks;
static u32 s_stubHash[MAX_STUBS];
static u32 s_stubOut[MAX_STUBS]; /* bit i: the callee reads r3+i; bits 8..: return width */
static int s_nstubs;
static const u8* s_stubCode[MAX_STUBS]; /* count, then the words of an out-writer to emulate */
static u32 s_funcs[MAX_FUNCS];
static int s_nfuncs;
static u32 s_code[MAX_CODE][2];
static int s_ncode;
#define MAX_ALIAS 4096
static u32 s_alias[MAX_ALIAS][3];
static int s_nalias;
static u32 s_r2, s_r13, s_stackTop, s_heapLo, s_heapSlots;
static u8* s_fileEnd = (u8*)FILE_AREA;
static u8* s_shadowEnd = (u8*)SHADOW_AREA;

static u32 be(const u8* p) { return (u32)p[0] << 24 | (u32)p[1] << 16 | (u32)p[2] << 8 | p[3]; }

static const u8* s_icallOut; /* (address, outMask) pairs sorted by address */
static int s_nicallOut;

/* outMask of the function at pc; every register when pc is not one we know */
static u32 icallMask(u32 pc) {
    int lo = 0, hi = s_nicallOut;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        u32 a = be(s_icallOut + 8 * mid);
        if (a == pc)
            return be(s_icallOut + 8 * mid + 4);
        if (a < pc)
            lo = mid + 1;
        else
            hi = mid;
    }
    return 0xFF;
}

static void map(u32 addr, u32 size, u32 prot) {
    int r = sys(SYS_MMAP, addr, size, prot, 0x32, (u32)-1);
    if ((u32)r != addr) {
        puts_("! mmap failed at");
        hex(addr);
        hex(size);
        hex((u32)r);
        putc_('\n');
        die("mmap failed");
    }
}

static void load(const char* path) {
    int fd = sys(SYS_OPEN, (u32)path, 0, 0, 0, 0);
    u8* p = s_fileEnd;
    u8* end;
    u32 i, n;
    if (fd < 0)
        die("cannot open image");
    for (;;) {
        int got = sys(SYS_READ, fd, (u32)s_fileEnd, 0x100000, 0, 0);
        if (got < 0)
            die("read failed");
        if (got == 0)
            break;
        s_fileEnd += got;
        if (s_fileEnd > (u8*)FILE_AREA + FILE_SIZE - 0x100000)
            die("image too large");
    }
    sys(SYS_CLOSE, fd, 0, 0, 0, 0);
    end = s_fileEnd;
    s_fileEnd = (u8*)(((u32)s_fileEnd + 15) & ~15u);
    if (be(p) != 0x44434B31)
        die("bad image magic");
    p += 4;
    while (p < end) {
        u32 tag = be(p), count = be(p + 4);
        p += 8;
        if (tag == 0x4D415053) { /* MAPS */
            for (i = 0; i < count; i++, p += 12)
                map(be(p), be(p + 4), be(p + 8));
        } else if (tag == 0x424C4B53) { /* BLKS */
            for (i = 0; i < count; i++) {
                Block* b;
                if (be(p + 12) & FLAG_PATCH) {
                    u32 addr = be(p), size = be(p + 4);
                    int k;
                    p += 16;
                    for (k = 0; k < s_nblocks; k++) {
                        Block* o = &s_blocks[k];
                        if (o->mode == MODE_STATIC && addr >= o->addr && addr + size <= o->addr + o->size) {
                            u8* d = (u8*)o->data + (addr - o->addr);
                            for (n = 0; n < size; n++)
                                d[n] = p[n];
                        }
                    }
                    for (n = 0; n < size; n++)
                        ((u8*)addr)[n] = p[n];
                    p += (size + 3) & ~3u;
                    continue;
                }
                b = &s_blocks[s_nblocks++];
                if (s_nblocks > MAX_BLOCKS)
                    die("too many blocks");
                b->addr = be(p);
                b->size = be(p + 4);
                b->mode = be(p + 8);
                b->flags = be(p + 12);
                p += 16;
                b->data = p;
                b->shadow = 0;
                if (b->mode == MODE_STATIC) {
                    u8* d = (u8*)b->addr;
                    for (n = 0; n < b->size; n++)
                        d[n] = p[n];
                    p += (b->size + 3) & ~3u;
                }
                if ((b->flags & FLAG_WATCH) && b->mode != MODE_STATIC) {
                    b->shadow = s_shadowEnd;
                    s_shadowEnd += (b->size + 15) & ~15u;
                }
            }
        } else if (tag == 0x53545542) { /* STUB: addr hash outMask */
            for (i = 0; i < count; i++, p += 16 + 4 * be(p + 12)) {
                u32* w = (u32*)be(p);
                u32 target = (u32)stub_entry;
                if (s_nstubs >= MAX_STUBS)
                    die("too many stubs");
                w[0] = 0x3D800000u | (target >> 16);          /* lis r12, hi */
                w[1] = 0x618C0000u | (target & 0xFFFFu);      /* ori r12, r12, lo */
                w[2] = 0x7D8903A6u;                           /* mtctr r12 */
                w[3] = 0x38000000u | (u32)s_nstubs;           /* li r0, index */
                w[4] = 0x4E800420u;                           /* bctr */
                s_stubOut[s_nstubs] = be(p + 8);
                s_stubCode[s_nstubs] = p + 12;
                s_stubHash[s_nstubs++] = be(p + 4);
            }
        } else if (tag == 0x46554E43) { /* FUNC */
            for (i = 0; i < count; i++, p += 4) {
                if (s_nfuncs >= MAX_FUNCS)
                    die("too many functions");
                s_funcs[s_nfuncs++] = be(p);
            }
        } else if (tag == 0x434F4445) { /* CODE: exec ranges */
            for (i = 0; i < count; i++, p += 8) {
                s_code[s_ncode][0] = be(p);
                s_code[s_ncode][1] = be(p) + be(p + 4);
                s_ncode++;
            }
        } else if (tag == 0x414C4941) { /* ALIA: true address -> loaded copy */
            for (i = 0; i < count; i++, p += 12) {
                if (s_nalias >= MAX_ALIAS)
                    die("too many aliases");
                s_alias[s_nalias][0] = be(p);
                s_alias[s_nalias][1] = be(p) + be(p + 4);
                s_alias[s_nalias][2] = be(p + 8);
                s_nalias++;
            }
        } else if (tag == 0x49434C4C) { /* ICLL: indirect call targets */
            s_icallOut = p;
            s_nicallOut = (int)count;
            p += count * 8;
        } else if (tag == 0x5041524D) { /* PARM */
            s_r2 = be(p);
            s_r13 = be(p + 4);
            s_stackTop = be(p + 8);
            s_heapLo = be(p + 12);
            s_heapSlots = be(p + 16);
            p += count * 4;
        } else {
            die("bad image tag");
        }
    }
}

/* ---- seeded values --------------------------------------------------- */

static u32 s_seed;

static u32 mixw(u32 a, u32 b) {
    u32 h = a * 0x9E3779B1u ^ (b + 0x7F4A7C15u) * 0x85EBCA77u;
    h ^= h >> 15;
    h *= 0xC2B2AE3Du;
    h ^= h >> 13;
    h *= 0x27D4EB2Fu;
    h ^= h >> 16;
    return h;
}

static const u32 s_floats[8] = {0x3F800000u, 0x40000000u, 0x3F000000u, 0xBF800000u,
                                0x41200000u, 0x00000000u, 0x42F6E979u, 0xC0490FDBu};

static u32 heapPointer(u32 h) { return s_heapLo + (h % s_heapSlots) * 16u; }

/* the initial word at an address of a random block */
static u32 s_pointerPct;
static int s_cursor;
static const u32 s_pointerPcts[4] = {97, 80, 60, 35};

static u32 randomWord(u32 addr) {
    u32 h = mixw(addr, s_seed);
    u32 k = h % 100u;
    h >>= 8;
    /* trials 16 up: a non-pointer word is a small value that rises with its offset,
       so a stream's position is below its limit and a bit read succeeds */
    if (s_cursor)
        return k < 50u ? heapPointer(h) : (addr & 0xFCu) * 8u + (h & 31u);
    /* the share of pointers changes per trial: pointer chains through
       globals and heap objects (vtables, lists) need dense pointers, flag
       and counter logic needs zeros and small values */
    if (k < s_pointerPct)
        return heapPointer(h);
    k = h % 10u;
    h >>= 4;
    if (k < 4)
        return 0;
    if (k < 5)
        return 1;
    if (k < 7)
        return s_floats[h % 8u];
    return (h % 8u) * 4u;
}

static void resetMemory(void) {
    int i;
    u32 n;
    for (i = 0; i < s_nblocks; i++) {
        Block* b = &s_blocks[i];
        u32* w = (u32*)b->addr;
        u32 words = b->size >> 2;
        if (!(b->flags & (FLAG_WATCH | FLAG_RESET)))
            continue;
        if (b->mode == MODE_STATIC) {
            const u8* d = b->data;
            u8* m = (u8*)b->addr;
            for (n = 0; n < b->size; n++)
                m[n] = d[n];
        } else if (b->mode == MODE_RANDOM) {
            for (n = 0; n < words; n++)
                w[n] = randomWord(b->addr + n * 4);
        } else {
            for (n = 0; n < words; n++)
                w[n] = 0;
        }
        if (b->shadow) {
            u32* s = (u32*)b->shadow;
            for (n = 0; n < words; n++)
                s[n] = w[n];
        }
    }
}

#define MAX_CHANGES 3000

static void reportMemory(void) {
    int i, changes = 0;
    u32 n, hash = 2166136261u;
    for (i = 0; i < s_nblocks; i++) {
        Block* b = &s_blocks[i];
        const u8* before;
        const u8* now = (const u8*)b->addr;
        if (!(b->flags & FLAG_WATCH))
            continue;
        before = b->shadow ? b->shadow : b->data;
        for (n = 0; n + 4 <= b->size; n += 4) {
            if (now[n] != before[n] || now[n + 1] != before[n + 1] || now[n + 2] != before[n + 2] ||
                now[n + 3] != before[n + 3]) {
                changes++;
                hash = (hash ^ (b->addr + n)) * 16777619u;
                hash = (hash ^ be(now + n)) * 16777619u;
                if (changes <= MAX_CHANGES) {
                    putc_('M');
                    hex(b->addr + n);
                    hex(be(before + n));
                    hex(be(now + n));
                    putc_('\n');
                }
            }
        }
    }
    putc_('E');
    hex((u32)changes);
    hex(hash);
    putc_('\n');
}

/* ---- calls out of the function under test ---------------------------- */

typedef struct {
    u32 index, lr, sp;
    u32 r[8];
    u32 r2, r13, pad;
    double f[8];
    u32 ret3, ret4;
    double retf;
    double zero; /* 136: loaded into the volatile FPRs on return */
} Stub;

extern "C" {
Stub g_stub;
}

static u32 s_callCount[MAX_STUBS];
static u32 s_icalls;
static u32 s_calls;
/* a loop around stubs ends by count, not by CPU time, which depends on the machine's load.
   run.py gives the limit (argv[7]). */
static u32 s_maxCalls;
static int s_inTest;
static int s_aborting; /* a signal redirected the trial to trial_abort */
static u32 s_timeout;

static void result(u32 key, u32 count, u32* r3, u32* r4, double* f1) {
    union { u32 w; float f; } u;
    u32 h = mixw(mixw(key, count), s_seed);
    u32 k = h % 10u;
    if (k < 3)
        *r3 = 0;
    else if (k < 5)
        *r3 = 1;
    else
        *r3 = heapPointer(h >> 8);
    *r4 = (h >> 4) % 4u;
    u.w = s_floats[(h >> 12) % 8u];
    *f1 = u.f;
}

/* a callee declared narrower than a word returns a clean r3 (run.narrow_returns) */
static u32 narrow(u32 width, u32 v) {
    switch (width) {
    case 1: return v & 0xFFu;
    case 2: return (u32)(int)(signed char)v;
    case 3: return v & 0xFFFFu;
    case 4: return (u32)(int)(short)v;
    case 5: return v != 0;
    }
    return v;
}

/* out-parameters: a callee that is stubbed never writes through its
   pointer arguments, so locals the caller passes by address would stay
   uninitialised, and their garbage depends on the frame layout. Every
   argument that points into the stack gets a deterministic word. An odd
   pointer can only be a byte, one at 2 mod 4 at most a halfword: they get the
   leading bytes of that word, which is what the same read sees when aligned.
   Registers the callee does not read hold leftovers, possibly the address of
   a live local of the caller: they are left alone. */
static void fillOut(u32 key, u32 count, u32 mask, const u32* r) {
    int i;
    for (i = 0; i < 8; i++) {
        u32 p = r[i];
        u32 size = p & 1 ? 1 : p & 2 ? 2 : 4;
        if ((mask >> i & 1) && p >= STACK_LO && p < s_stackTop && size <= s_stackTop - p) /* p + size may wrap */ {
            const u8* v = (const u8*)&s_floats[mixw(mixw(key, count), i) % 8u];
            u32 n;
            for (n = 0; n < size; n++)
                ((u8*)p)[n] = v[n];
        }
    }
}

/* a callee that only copies words or zeroes through its pointer arguments (image.out_writer:
   lwz r0,d(rA); li r0,0; stw r0,d(rA); blr) is run here: a made-up word there faults the caller */
static void emulate(const u8* code, const u32* r) {
    u32 i, n = be(code), r0 = 0;
    for (i = 0; i + 1 < n; i++) { /* the last word is blr */
        u32 w = be(code + 4 + 4 * i);
        u32* ea = (u32*)(r[(w >> 16 & 31) - 3] + (u32)(int)(short)w);
        if (w >> 26 == 32)
            r0 = *ea;
        else if (w >> 26 == 36)
            *ea = r0;
        else
            r0 = 0;
    }
}

extern "C" void stub_record(void) {
    Stub* s = &g_stub;
    int i;
    if (s->index >= (u32)s_nstubs)
        die("bad stub index");
    putc_('C');
    hex(s->index);
    for (i = 0; i < 8; i++)
        hex(s->r[i]);
    for (i = 0; i < 8; i++)
        hexd(s->f[i]);
    putc_('\n');
    if (++s_calls > s_maxCalls) {
        puts_("X loop\n");
        trial_abort();
    }
    if (be(s_stubCode[s->index])) {
        emulate(s_stubCode[s->index], s->r);
        s->ret3 = s->r[0];
        s->ret4 = s->r[1];
        s->retf = s->f[0];
        s_callCount[s->index]++;
        return;
    }
    fillOut(s_stubHash[s->index], s_callCount[s->index], s_stubOut[s->index], s->r);
    result(s_stubHash[s->index], s_callCount[s->index]++, &s->ret3, &s->ret4, &s->retf);
    s->ret3 = narrow(s_stubOut[s->index] >> 8, s->ret3);
}

/* ---- signals --------------------------------------------------------- */

#define SIGILL 4
#define SIGTRAP 5
#define SIGBUS 7
#define SIGFPE 8
#define SIGSEGV 11
#define SIGPROF 27

typedef struct {
    u32 handler, flags, restorer;
    u32 mask[2];
} KSigaction;

static int inCode(u32 pc) {
    int i;
    for (i = 0; i < s_ncode; i++)
        if (pc >= s_code[i][0] && pc < s_code[i][1])
            return 1;
    return 0;
}

static void timer(u32 ms);

/* Tested code can smash the harness stack, and trial_abort restores from it.
   The timer is armed again so that a silent loop on the way back ends too. */
static void abortTrial(u32* gregs) {
    s_aborting = 1;
    gregs[32] = (u32)trial_abort;
    timer(s_timeout);
}

static int s_lenient;

/* emulates the load at pc as reading 0; 0 when the instruction is not a load */
static int skipLoad(u32* gregs, double* fregs) {
    u32 w = *(const u32*)gregs[32];
    u32 op = w >> 26, rd = w >> 21 & 31, ra = w >> 16 & 31;
    u32 ea = ra ? gregs[ra] : 0;
    int fp, update;
    if (op >= 32 && op <= 51 && (op < 36 || (op >= 40 && op < 44) || op >= 48)) {
        fp = op >= 48;
        update = op & 1;
        ea += (u32)(int)(short)w;
    } else if (op == 31) {
        switch (w >> 1 & 0x3FF) {
        case 23: case 87: case 279: case 343: case 534: case 790: fp = 0, update = 0; break;
        case 55: case 119: case 311: case 375: fp = 0, update = 1; break;
        case 535: case 599: fp = 1, update = 0; break;
        case 567: case 631: fp = 1, update = 1; break;
        default: return 0;
        }
        ea += gregs[w >> 11 & 31];
    } else {
        return 0;
    }
    if (fp)
        fregs[rd] = 0.0;
    else
        gregs[rd] = 0;
    if (update)
        gregs[ra] = ea;
    gregs[32] += 4;
    return 1;
}

/* the counter of a delay loop at pc (bdnz to itself, or addic. rD,rD,-1; bne) is set to
   its last turn; 0 when pc is not in one */
static int endDelayLoop(u32* gregs) {
    const u32* p = (const u32*)gregs[32];
    u32 w = p[0], rd;
    if ((w & 0xFFDFFFFFu) == 0x42000000u) {
        gregs[35] = 1; /* CTR */
        return 1;
    }
    if (w == 0x4082FFFCu)
        w = p[-1];
    else if (p[1] != 0x4082FFFCu)
        return 0;
    rd = w >> 21 & 31;
    if (w != (0x3400FFFFu | rd << 21 | rd << 16))
        return 0;
    gregs[rd] = 1;
    return 1;
}

static void handler(int sig, void* info, void* context) {
    u32* gregs = *(u32**)((u8*)context + 48); /* uc_regs */
    double* fregs = (double*)(gregs + 48);
    u32 pc = gregs[32];
    u32 addr = ((u32*)info)[3];
    int i;
    if (sig == SIGPROF && s_flushing) {
        timer(1); /* try again after the write */
        return;
    }
    if (s_aborting) { /* trial_abort did not get back: nothing left to trust */
        puts_("X smashed\n");
        flush();
        sys(SYS_EXIT, 3, 0, 0, 0, 0);
    }
    if (!s_inTest) {
        puts_("! signal outside the test\n");
        die("harness fault");
    }
    /* a delay loop only counts down: finish it at once */
    if (sig == SIGPROF && inCode(pc) && endDelayLoop(gregs)) {
        timer(s_timeout);
        return;
    }
    if (sig == SIGSEGV && s_lenient && inCode(pc) && pc != addr && skipLoad(gregs, fregs))
        return;
    /* pc outside the tested code and outside the harness: an instruction
       fetch fault (qemu reports si_addr 0 for mapped, non-executable pages) */
    if ((sig == SIGSEGV || sig == SIGILL) && !inCode(pc) && pc >= 0x02000000u) {
        /* a jump or call to the true address of a function we loaded
           (jump tables and function pointers in the retail data) */
        for (i = 0; i < s_nalias; i++) {
            if (pc >= s_alias[i][0] && pc < s_alias[i][1]) {
                gregs[32] = s_alias[i][2] + (pc - s_alias[i][0]);
                return;
            }
        }
    }
    if (sig == SIGSEGV && !inCode(pc) && (pc == addr || pc >= 0x02000000u)) {
        /* a call through a pointer to memory that is not code */
        putc_('I');
        hex(pc);
        for (i = 0; i < 8; i++)
            hex(gregs[3 + i]);
        for (i = 0; i < 8; i++)
            hexd(fregs[1 + i]);
        putc_('\n');
        if (++s_icalls > 2000) {
            puts_("X loop\n");
            abortTrial(gregs);
            return;
        }
        {
            u32 r3, r4;
            double f1;
            fillOut(pc, s_icalls, icallMask(pc), gregs + 3);
            result(pc, s_icalls, &r3, &r4, &f1);
            gregs[3] = r3;
            gregs[4] = r4;
            fregs[1] = f1;
        }
        gregs[32] = gregs[36];
        return;
    }
    /* drop a line the signal interrupted */
    while (s_used > 0 && s_out[s_used - 1] != '\n')
        s_used--;
    putc_('X');
    puts_(sig == SIGPROF ? " timeout" : sig == SIGILL ? " ill" : sig == SIGTRAP ? " trap" : sig == SIGSEGV ? " segv" : " signal");
    hex(inCode(pc) ? pc : 0);
    hex(pc);
    hex(addr);
    putc_('\n');
    abortTrial(gregs);
}

static void install(int sig) {
    KSigaction a;
    a.handler = (u32)handler;
    a.flags = 0x4u | 0x08000000u | 0x40000000u; /* SA_SIGINFO | SA_ONSTACK | SA_NODEFER */
    a.restorer = 0;
    a.mask[0] = a.mask[1] = 0;
    if (sys(SYS_RT_SIGACTION, sig, (u32)&a, 0, 8, 0) < 0)
        die("sigaction failed");
}

static void timer(u32 ms) {
    u32 t[4];
    t[0] = 0;
    t[1] = 0;
    t[2] = ms / 1000;
    t[3] = (ms % 1000) * 1000;
    /* ITIMER_PROF: CPU time, so that machine load cannot time out one side only */
    sys(SYS_SETITIMER, 2, (u32)t, 0, 0, 0);
}

/* ---- main ------------------------------------------------------------ */

typedef struct {
    u32 gpr[32];
    double fpr[32];
} Regs;

static Regs s_regs;

static const double s_args[8] = {1.0, 0.5, -2.0, 0.0, 100.0, 3.25, 0.25, -1.0};

int main(int argc, char** argv) {
    u32 seeds, first, last, timeout, f, t;
    int i;
    if (argc < 8)
        die("usage: harness world unit seeds first last timeout-ms max-calls [lenient]");
    map(FILE_AREA, FILE_SIZE, 3);
    map(SHADOW_AREA, 0x04000000u, 3);
    map(ALTSTACK, ALTSTACK_SIZE, 3);
    load(argv[1]);
    load(argv[2]);
    seeds = number(argv[3]);
    first = number(argv[4]);
    last = number(argv[5]);
    timeout = number(argv[6]);
    s_timeout = timeout;
    s_maxCalls = number(argv[7]);
    s_lenient = argc > 8;
    if (last >= (u32)s_nfuncs)
        last = s_nfuncs - 1;
    {
        u32 ss[3];
        ss[0] = ALTSTACK;
        ss[1] = 0;
        ss[2] = ALTSTACK_SIZE;
        if (sys(SYS_SIGALTSTACK, (u32)ss, 0, 0, 0, 0) < 0)
            die("sigaltstack failed");
    }
    install(SIGILL);
    install(SIGTRAP);
    install(SIGBUS);
    install(SIGFPE);
    install(SIGSEGV);
    install(SIGPROF);
    for (f = first; f <= last && f < (u32)s_nfuncs; f++) {
        for (t = 0; t < seeds; t++) {
            u32 h;
            s_seed = mixw(t + 1, 0x5EED);
            s_pointerPct = s_pointerPcts[t & 3];
            s_cursor = t >= 16;
            resetMemory();
            for (i = 0; i < s_nstubs; i++)
                s_callCount[i] = 0;
            s_icalls = 0;
            s_calls = 0;
            for (i = 0; i < 32; i++) {
                s_regs.gpr[i] = 0;
                s_regs.fpr[i] = 0.0;
            }
            for (i = 0; i < 8; i++) {
                h = mixw(mixw(f, t), 100 + i);
                if (i == 0 || (h & 1) || t == 0 || s_cursor)
                    s_regs.gpr[3 + i] = heapPointer(h >> 4);
                else if (h & 2)
                    s_regs.gpr[3 + i] = (h >> 4) % 4u;
                else
                    s_regs.gpr[3 + i] = s_floats[(h >> 4) % 8u];
                s_regs.fpr[1 + i] = s_args[(h >> 12) % 8u];
            }
            s_regs.gpr[1] = s_stackTop;
            s_regs.gpr[2] = s_r2;
            s_regs.gpr[13] = s_r13;
            putc_('T');
            hex(f);
            hex(t);
            putc_('\n');
            s_inTest = 1;
            timer(timeout);
            if (call_fn(s_funcs[f], &s_regs) == 0) {
                timer(0);
                s_inTest = 0;
                putc_('R');
                hex(s_regs.gpr[3]);
                hex(s_regs.gpr[4]);
                hexd(s_regs.fpr[1]);
                putc_('\n');
            } else {
                timer(0);
                s_inTest = 0;
                s_aborting = 0;
            }
            reportMemory();
        }
        flush();
    }
    flush();
    return 0;
}
