// REL unit .text 0x20D374 (fn_1_20D374): three-group (or single-group)
// slot dispatch on arg1 selected by the byte at arg0+0x0C. Verified
// against the retail disassembly (all slot arguments read from the
// register setup).
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same slot calls and
// arguments; GC/2.7 register allocation/scheduling differs.

typedef unsigned char u8;
typedef signed long s32;

struct VtBig {
    u8 pad000[0x440];
    void (*slot440)(void* self, s32 a, s32 b, s32 c, s32 d, s32 e); // +0x440
    u8 pad444[0x450 - 0x444];
    void (*slot450)(void* self, s32 a, s32 b, s32 c, s32 d, s32 e); // +0x450
    u8 pad454[0x458 - 0x454];
    void (*slot458)(void* self, s32 a, s32 b, s32 c, s32 d, s32 e); // +0x458
    u8 pad45C[0x460 - 0x45C];
    void (*slot460)(void* self, s32 a, s32 b, s32 c, s32 d, s32 e); // +0x460
    u8 pad464[0x468 - 0x464];
    void (*slot468)(void* self, s32 a, s32 b);                      // +0x468
    u8 pad46C[0x470 - 0x46C];
    void (*slot470)(void* self, s32 a, s32 b);                      // +0x470
};

struct Arg374 {
    u8 pad00[0x0C];
    u8 byteC;   // +0x0C
};

static inline void group374(VtBig* vt, void* self, s32 n, s32 a458, s32 b458, s32 c458, s32 d458, s32 a440, s32 b440, s32 c440, s32 d440, s32 e440) {
    vt->slot440(self, n, a440, b440, c440, d440, e440);
    vt->slot450(self, n, 0, 0, 0, 1);
    vt->slot468(self, n, 3);
    vt->slot458(self, n, a458, b458, c458, d458);
    vt->slot460(self, n, 0, 0, 0, 1);
    vt->slot470(self, n, 3);
}

extern "C" void fn_1_20D374(Arg374* arg0, void* arg1) {
    VtBig* vt = (VtBig*)*(void***)arg1;
    if (arg0->byteC != 0) {
        group374(vt, arg1, 0, 7, 7, 7, 4, 0x12, 0xD, 8, 0x12);
        group374(vt, arg1, 1, 7, 7, 7, 3, 3, 8, 7, 0x12);
        group374(vt, arg1, 2, 7, 7, 7, 5, 0x12, 8, 7, 3);
        return;
    }
    group374(vt, arg1, 0, 7, 5, 4, 7, 0x12, 0xD, 8, 0x12);
}
