// DOL .text 0x801AB860..0x801AB994: manager call with the two stored
// arguments (fn_801AB860) and the indexed dispatch of lbl_802761E8
// (fn_801AB950). Struct layouts match ig_801ab3ac.cpp.
//
// EQUIVALENT: reconstructed from the retail disassembly, not matched.

extern "C" {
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
extern Pair lbl_802761E8[];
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

extern "C" void fn_801AB860(void* a, void* b) {
    Mc* g = &lbl_80276120;
    mc_enter(g);
    g->ctxB0 = a;
    g->ctxB4 = b;
    mc_leave(g);
}

extern "C" void fn_801AB950(int idx) {
    Pair* p = &lbl_802761E8[idx];
    if (p->fn)
        p->fn(p->arg);
}
