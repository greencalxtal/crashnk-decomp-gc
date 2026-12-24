// cri unit .text 0x801CF6E4-0x801CFA48
// Stream-state helpers on the CRI slot object: the 549-word state copy (self+0x78 <-> the
// record at p), the 0x1BF header search (fn_801CF930) and the 0x800-byte buffer load (fn_801CF7E4).

#define FI(p, off) (*(int*)((char*)(p) + (off)))
#define FP(p, off) (*(void**)((char*)(p) + (off)))
#define FU(p, off) (*(unsigned*)((char*)(p) + (off)))
#define P2I(p) ((int)(unsigned long)(p))

extern "C" {
void fn_801B0964(void* dst, const void* src, int n);
int fn_801D0008(void* self);
void* fn_801DDFFC(int a, int b);
int fn_801DDD9C(void* p, int* flag);
void fn_801DDFD0(void* e);
void fn_801CF0D0(void* p, void* self);
}

// Copies the 0x930..0x938 snapshot from +0x9C..+0xA4.
static void state_sync(char* self) {
    FI(self, 0x930) = FI(self, 0x9C);
    FI(self, 0x934) = FI(self, 0xA0);
    FI(self, 0x938) = FI(self, 0xA4);
}

extern "C" void fn_801CF6E4(void* self) {
    void* p = fn_801DDFFC(P2I((char*)self + 0x94), FI(self, 0x90));
    if (p != 0) {
        fn_801CF0D0(p, self);
        fn_801DDFD0(p);
    }
}

extern "C" void fn_801CF738(void* self) {
    char* p;
    int i;
    if (FP(self, 0x2908) == 0) return;
    p = fn_801D0008(self) > 0 ? 0 : (char*)FP(self, 0x2908) + 0xC;
    if (p == 0) return;
    for (i = 0; i < 549; i++) FU(self, 0x78 + i * 4) = ((unsigned*)p)[i];
    fn_801CF6E4((char*)self + 0x78);
    state_sync((char*)self);
}

extern "C" int fn_801CF7E4(void* self, const void* src, int size) {
    char* e = (char*)self;
    int n;
    int i;
    char* p;
    if (FI(e, 0x78) != 0) return 0;
    n = size < 0x800 ? size : 0x800;
    fn_801B0964(e + 0x10C, src, n);
    FI(e, 0x108) = n;
    fn_801CF6E4(e + 0x78);
    state_sync(e);
    if (FP(e, 0x2908) == 0) return 1;
    p = fn_801D0008(e) > 0 ? 0 : (char*)FP(e, 0x2908) + 0xC;
    if (p != 0) {
        for (i = 0; i < 549; i++) ((unsigned*)p)[i] = FU(e, 0x78 + i * 4);
    }
    return 1;
}

extern "C" int fn_801CF8D4(void* a, int b) {
    void* p = fn_801DDFFC(P2I(a), b);
    int v = 0;
    if (p == 0) return 0;
    if (fn_801DDD9C(p, &v) == 0) v = 0;
    fn_801DDFD0(p);
    return v;
}

#define WORD_AT(a) \
    (((unsigned)(a)[0] << 24) | ((unsigned)(a)[1] << 16) | ((unsigned)(a)[2] << 8) | (a)[3])

// Retail calls fn_801CF7E4 here instead of inlining it.
#pragma dont_inline on
// Finds the 0x1BF marker at a-6 (or a-8) and forwards the record at a-12 to fn_801CF7E4.
extern "C" int fn_801CF930(void* self, int type, const unsigned char* a5, int v6, int* out) {
    const unsigned char* a = a5 - 6;
    int r29 = v6 + 6;
    int v = 0;
    void* p;
    int ok;
    *out = 0;
    if (type != 2) return 0;
    if (WORD_AT(a) != 0x1BF) {
        if (WORD_AT(a - 2) != 0x1BF) return 0;
        a -= 2;
        r29 += 2;
    }
    p = fn_801DDFFC(P2I(a - 12), r29 + 12);
    if (p == 0) {
        ok = 0;
    } else {
        if (fn_801DDD9C(p, &v) == 0) v = 0;
        fn_801DDFD0(p);
        ok = v;
    }
    if (ok == 0) return 0;
    *out = fn_801CF7E4(self, a - 12, r29 + 12);
    return 1;
}
#pragma dont_inline reset
