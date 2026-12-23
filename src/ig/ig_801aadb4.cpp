// DOL .text 0x801AADB4..0x801AB050: channel table (fn_801AADB4, fn_801AAE04,
// fn_801AAF9C, fn_801AAFEC). lbl_80271514 holds 256 channels of 0x40 bytes;
// lbl_80271510 counts the users of the table.
//
// EQUIVALENT: reconstructed from the retail disassembly, not matched.

extern "C" {
void fn_801AA048(void);
void fn_801AA094(void);
void fn_801AAD48(void* c);
void fn_801AB050(void* ctx, int code);
void* memset(void* p, int v, unsigned long n);
extern char lbl_8022D4F0[];
extern char lbl_801EAE68[];
extern int lbl_80271510;
}

typedef void (*ChanCb)(void*, int);

struct Chan {
    void* vt0;    // 0x00 lbl_8022D4F0
    int flag;     // 0x04 in use
    void* vt8;    // 0x08 lbl_801EAE68
    int avail1;   // 0x0C
    int avail0;   // 0x10
    int pos0;     // 0x14
    int pos1;     // 0x18
    char* base;   // 0x1C
    int size;     // 0x20
    int cap;      // 0x24
    int cnt0;     // 0x28
    int pad2c;    // 0x2C
    int cnt1;     // 0x30
    int pad34;    // 0x34
    ChanCb cb;    // 0x38
    void* cbctx;  // 0x3C
};

extern "C" {
extern Chan lbl_80271514[];
}

extern "C" void fn_801AADB4(Chan* c) {
    fn_801AA094();
    if (c) {
        memset(c, 0, 0x40);
        c->flag = 0;
    }
    fn_801AA048();
}

/* Claims the first free channel and starts it on the ring at base; returns
 * 0 when all 256 are in use. */
extern "C" Chan* fn_801AAE04(char* base, int size, int cap) {
    fn_801AA094();
    int i = 0;
    while (i < 0x100 && lbl_80271514[i].flag != 0)
        i++;
    Chan* c = 0;
    if (i != 0x100) {
        c = &lbl_80271514[i];
        c->flag = 1;
        c->vt0 = lbl_8022D4F0;
        c->vt8 = lbl_801EAE68;
        c->base = base;
        c->size = size;
        c->cap = cap;
        c->cb = fn_801AB050;
        c->cbctx = c;
        fn_801AAD48(c);
    }
    fn_801AA048();
    return c;
}

extern "C" void fn_801AAF9C(void) {
    fn_801AA094();
    if (--lbl_80271510 == 0)
        memset(lbl_80271514, 0, 0x4000);
    fn_801AA048();
}

/* The retail body also loads lbl_801EAE64 into a register it never uses;
 * a read of read-only data has no effect, so it is dropped. */
extern "C" void fn_801AAFEC(void) {
    fn_801AA094();
    if (lbl_80271510 == 0)
        memset(lbl_80271514, 0, 0x4000);
    lbl_80271510++;
    fn_801AA048();
}
