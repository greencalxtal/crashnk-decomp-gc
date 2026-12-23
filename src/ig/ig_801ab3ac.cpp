// DOL .text 0x801AB3AC..0x801AB840: manager refcount, the reference guard
// (fn_801AB3AC) and the four pair groups run by fn_801AB600..fn_801AB7B0.
// lbl_80276120 is the manager; offsets are the retail ones.
//
// EQUIVALENT: reconstructed from the retail disassembly, not matched.

extern "C" {
void* memset(void* p, int v, unsigned long n);
void fn_801ABF68(void* p, int a, int b);
extern char lbl_801EAEBC[];
}

typedef int (*PairFn)(void*);

struct Pair {
    PairFn fn;
    void* arg;
};

struct Mc {
    int refs;                  // 0x00
    int cnt;                   // 0x04
    int flag;                  // 0x08
    unsigned char _0c[0x20];   // 0x0C..0x2B
    int (*fn2c)(void*);        // 0x2C
    unsigned char _30[0x80];   // 0x30..0xAF
    void* ctxB0;               // 0xB0
    void* ctxB4;               // 0xB4
    void (*fnB8)(void*);       // 0xB8
    void* ctxBC;               // 0xBC
    void (*fnC0)(void*);       // 0xC0
    void* ctxC4;               // 0xC4
    unsigned char _c8[0xA0];   // 0xC8..0x167
    unsigned char _168[0x120]; // pair groups at 0x168..0x287
    int flags[8];              // 0x288
    int ctr[8];                // 0x2A8
};

extern "C" {
extern Mc lbl_80276120;
}

static void mc_enter(Mc* g) {
    if (g->fnC0) {
        g->fnC0(g->ctxC4);
        if (g->cnt == 0)
            g->flag = 1;
        g->cnt++;
    }
}

static void mc_leave(Mc* g) {
    if (g->fnB8) {
        if (--g->cnt == 0) {
            if (g->flag != 1)
                fn_801ABF68(lbl_801EAEBC, g->flag, 1);
            g->flag = 0;
        }
        g->fnB8(g->ctxBC);
    }
}

static void mc_clear(Mc* g) {
    memset(g->flags, 0, 0x20);
    memset(&g->fnC0, 0, 8);
    memset(&g->fnB8, 0, 8);
    for (int k = 0; k < 6; k++)
        g->ctr[k] = 0;
    g->fn2c = 0;
}

/* Runs the six (fn, arg) pairs at byte offset `off`, flagging slot idx while
 * each one runs, and ORs their results. */
static int mc_run(Mc* g, int off, int idx) {
    Pair* p = (Pair*)((char*)g + off);
    int acc = 0;
    for (int k = 0; k < 6; k++, p++) {
        if (p->fn) {
            g->flags[idx] = 1;
            acc |= p->fn(p->arg);
            g->flags[idx] = 0;
        }
    }
    g->ctr[idx]++;
    return acc;
}

extern "C" int fn_801AB3AC(void* p) {
    Mc* g = &lbl_80276120;
    if (g->fn2c)
        return g->fn2c(p);
    mc_enter(g);
    int* ip = (int*)p;
    int old = *ip;
    *ip = 1;
    unsigned t = (1u - (unsigned)old) | ((unsigned)old - 1u);
    int r = (int)(t >> 31);
    mc_leave(g);
    return r;
}

extern "C" void fn_801AB4C0(void) {
    Mc* g = &lbl_80276120;
    if (--g->refs == 0) {
        mc_clear(g);
        memset(&g->ctxB0, 0, 8);
    }
}

extern "C" void fn_801AB568(void) {
    Mc* g = &lbl_80276120;
    if (g->refs == 0)
        mc_clear(g);
    g->refs++;
}

extern "C" int fn_801AB600(void) { return mc_run(&lbl_80276120, 0x228, 6); }
extern "C" int fn_801AB690(void) { return mc_run(&lbl_80276120, 0x1F8, 5); }
extern "C" int fn_801AB720(void) { return mc_run(&lbl_80276120, 0x1C8, 4); }
extern "C" int fn_801AB7B0(void) { return mc_run(&lbl_80276120, 0x168, 2); }
