// CRI LSC (ADX linked stream control) entry table: open, close, the flag and
// count accessors and the 16-entry sweep (.text 0x801A946C..0x801A9B58)
//
// EQUIVALENT: reconstructed from the retail disassembly, not matched.

#pragma auto_inline off  // retail calls these, it does not inline them

extern "C" {
void* memset(void* p, int v, unsigned long n);
unsigned long strlen(const char* s);
void fn_801A9338(const char* fmt, ...);
void fn_801A942C(int* lock);
void fn_801A944C(int* lock);
void fn_801A1D40(void* stm);
void fn_801A9E00(void* lsc);
extern const char lbl_801EAD00[];
extern const char lbl_801EAD24[];
extern const char lbl_801EAD48[];
extern char lbl_8026ECFC[];
}

struct LscCb {
    void (*func)(void* ctx, void* arg);  // +0x0
    void* ctx;                           // +0x4
    void* arg;                           // +0x8
};
extern "C" LscCb lbl_8026ECE8;

struct LscEnt {  // 0x20, the ring of stream records at +0x38
    unsigned int x0;   // +0x0 start offset
    const char* name;  // +0x4
    unsigned int sum;  // +0x8 sum of the name words
    int dir;           // +0xC
    int ofs;           // +0x10
    int nsct;          // +0x14
    int stat;          // +0x18
    int nread;         // +0x1C
};

struct Lsc {  // 0x238
    signed char used;       // +0x0
    unsigned char stat;     // +0x1
    signed char reading;    // +0x2
    unsigned char fromFile; // +0x3
    unsigned char pause;    // +0x4
    char pad5[3];
    void* sj;               // +0x8
    int padC[2];
    int thr;                // +0x14
    int total;              // +0x18
    int x1c;                // +0x1C ring cursor
    int rd;                 // +0x20
    int num;                // +0x24
    void* stm;              // +0x28
    int nsct;               // +0x2C
    int pad30[2];
    LscEnt ent[16];         // +0x38
};

// the close step shared by the close paths
static void lscClose(Lsc* a) {
    a->stat = 0;
    if (a->stm && a->reading == 1) {
        fn_801A1D40(a->stm);
        a->reading = 0;
    }
    a->nsct = 0;
    a->x1c = 0;
    a->rd = 0;
    a->num = 0;
    a->pad30[1] = 0;
}

extern "C" void fn_801A946C(Lsc* a, int v) {
    if (!a) {
        fn_801A9338(lbl_801EAD00);
        return;
    }
    a->fromFile = (unsigned char)v;
}

extern "C" void fn_801A94A8(void) {
    if (lbl_8026ECE8.func) lbl_8026ECE8.func(lbl_8026ECE8.ctx, lbl_8026ECE8.arg);
}

extern "C" void fn_801A94E8(Lsc* a, int v) {
    if (!a) {
        fn_801A9338(lbl_801EAD00);
        return;
    }
    if (v < 0 || v > a->total) {
        fn_801A9338(lbl_801EAD24, v);
        return;
    }
    a->thr = v;
}

extern "C" int fn_801A954C(Lsc* a) {
    if (!a) {
        fn_801A9338(lbl_801EAD00);
        return -1;
    }
    return a->num;
}

extern "C" int fn_801A958C(Lsc* a) {
    if (!a) {
        fn_801A9338(lbl_801EAD00);
        return -1;
    }
    return (signed char)a->stat;
}

extern "C" void fn_801A95D0(void) {
    int lock;
    fn_801A944C(&lock);
    Lsc* t = (Lsc*)lbl_8026ECFC;
    for (int i = 0; i < 16; i++, t++) {
        if (t->used == 1) fn_801A9E00(t);
    }
    fn_801A942C(&lock);
}

extern "C" void fn_801A963C(Lsc* a) {
    if (!a) {
        fn_801A9338(lbl_801EAD00);
        return;
    }
    if (a->stat == 0) return;
    lscClose(a);
}

extern "C" void fn_801A96F8(Lsc* a) {
    if (!a) {
        fn_801A9338(lbl_801EAD00);
        return;
    }
    int lock;
    fn_801A944C(&lock);
    if (a->stat != 0) lscClose(a);
    a->stat = (a->num > 0) ? 2 : 1;
    fn_801A942C(&lock);
}

// open: append a record to the ring and return its start offset
extern "C" int fn_801A9808(Lsc* a, const char* name, unsigned int dir, unsigned int ofs, unsigned int nsct) {
    if (!a) {
        fn_801A9338(lbl_801EAD00);
        return -1;
    }
    if (a->num >= 16) return -1;
    if (!name) {
        fn_801A9338(lbl_801EAD48, name);
        return -1;
    }
    int cur = a->x1c;
    int prev = (cur + 15) & 15;
    unsigned int base = (a->ent[prev].x0 == 0x7FFFFFFF) ? 0 : a->ent[prev].x0 + 1;
    LscEnt* e = &a->ent[cur];
    e->x0 = base;
    e->name = name;
    unsigned long words = strlen(name) / 4;
    const unsigned int* w = (const unsigned int*)name;
    unsigned int sum = 0;
    for (unsigned long i = 0; i < words; i++) sum += w[i];
    e->sum = sum;
    e->dir = dir;
    e->ofs = ofs;
    e->nsct = nsct;
    e->stat = 0;
    e->nread = 0;
    a->num++;
    a->x1c = (cur + 1) & 15;
    if (a->stat == 1) a->stat = 2;
    return base;
}

extern "C" int fn_801A9A48(Lsc* a, const char* name) {
    return fn_801A9808(a, name, 0, 0, 0xFFFFF);
}

extern "C" void fn_801A9A78(Lsc* a, void* stm) {
    a->stm = stm;
}

extern "C" void fn_801A9A80(Lsc* a) {
    if (!a) return;
    if (a->stat != 0) lscClose(a);
    a->used = 0;
    memset(a, 0, 0x238);
}
