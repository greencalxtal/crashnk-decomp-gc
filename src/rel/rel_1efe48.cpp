// REL unit .text 0x1EFE48..0x1EFFBC: slot-0x60 notify with the
// +0x258/+0x25C pair of the global at lbl_1_bss_58FB8 (when set),
// and the slot-0x70/0x31C/0x58/0x6C sequence that swaps the +0x14
// reference through slot 0x54 and releases it. Verified against
// the retail disassembly (the m2c draft mangles the slot-0x54
// receiver). Type and member names are placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments verified against the retail disassembly; GC/2.7
// register allocation/scheduling differs (see the fuzzy rows).

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct Rt {
    void** vt;
    u32 rc;
};

struct GlobFB {
    u8 pad000[0x258];
    void* f258;       // +0x258
    void* f25C;       // +0x25C
};

struct Self48 {
    u8 pad00[8];
    void* f8;         // +0x08
    void* fC;         // +0x0C
    void* f10;        // +0x10
    Rt* f14;          // +0x14
    void* f18;        // +0x18
    void* f1C;        // +0x1C
};

struct Vt60 {
    u8 pad000[0x58];
    void (*slot58)(void* self, void* arg);    // +0x58
    u8 pad5C[0x60 - 0x5C];
    void (*slot60)(void* self, void* a, void* b); // +0x60
    u8 pad64[0x6C - 0x64];
    Rt* (*slot6C)(void* self);                // +0x6C
    void (*slot70)(void* self);               // +0x70
};

struct Vt31C {
    u8 pad000[0x31C];
    void (*slot31C)(void* self, s32 a, void* b); // +0x31C
};

struct Vt54 {
    u8 pad000[0x54];
    void (*slot54)(void* self, void* arg);    // +0x54
};

extern "C" {
void fn_800590E4(void* p);
void fn_800FD04C(void* a, void* b);
extern GlobFB* lbl_1_bss_58FB8;
}

static inline void releaseRef(Rt* p) {
    if (!p)
        return;
    p->rc = p->rc - 1;
    if ((p->rc & 0x7FFFFF) == 0)
        fn_800590E4(p);
}

static inline void keepRef(Rt* p) {
    if (p)
        p->rc = p->rc + 1;
}

extern "C" void fn_1_1EFE48(Self48* arg0) {
    if (lbl_1_bss_58FB8 != 0) {
        void* obj = arg0->fC;
        ((Vt60*)*(void***)obj)->slot60(obj, lbl_1_bss_58FB8->f258, lbl_1_bss_58FB8->f25C);
    }
}

extern "C" void fn_1_1EFE94(Self48* arg0) {
    void* objC = arg0->fC;
    ((Vt60*)*(void***)objC)->slot70(objC);
    ((Vt31C*)*(void***)arg0->f8)->slot31C(arg0->f8, 0, arg0->f18);
    fn_800FD04C(objC, arg0->f1C);
    ((Vt60*)*(void***)objC)->slot58(objC, arg0->f10);
    Rt* temp = ((Vt60*)*(void***)objC)->slot6C(objC);
    keepRef(temp);
    releaseRef(arg0->f14);
    arg0->f14 = temp;
    if (arg0->f14 != 0) {
        ((Vt54*)*(void***)arg0->f14)->slot54(arg0->f14, arg0->f8);
        releaseRef(arg0->f14);
        arg0->f14 = 0;
    }
}
