// REL unit .text 0x1EFA5C..0x1EFDF8: filtered forwards gated on the
// +0x2C index word (-1 selects the +0x18 holder, otherwise the
// +0x1C-indexed slot) through fn_80166B74/fn_80166B24/fn_80112E94
// and the fn_8011318C != -1 variants, plus the two drain loops over
// the +0x1C counts. Verified against the retail disassembly.
// Type and member names are placeholders.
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

struct ArgObj {
    u8 pad00[0x18];
    void* f18;        // +0x18
    u8 pad1C[0x2C - 0x1C];
    s32 f2C;          // +0x2C
};

struct SelfA5 {
    u8 pad00[0xC];
    void* fC;         // +0x0C
    void* f10;        // +0x10
    void* f14;        // +0x14
    void* f18;        // +0x18
    void* slots1C[4]; // +0x1C..+0x2C
};

struct HolderC {
    u8 pad000[0x1C];
    void* f1C;        // +0x1C
};

extern "C" {
void fn_800590E4(void* p);
unsigned char fn_8005A5AC(void* object, void* meta);
void fn_80112E94(void* a, void* b);
s32 fn_8011318C(void* a, void* b);
void fn_8011302C(Rt** out, void* a, s32 b);
void fn_80166B74(void* a, void* b);
void fn_80166B24(void* a, void* b);
extern void* lbl_1_bss_58FA4;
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

static inline Rt* castFilter(Rt* p, void* meta) {
    Rt* node = 0;
    if (p && fn_8005A5AC(p, meta) != 0)
        node = p;
    return node;
}

extern "C" s32 fn_1_1EFA5C(SelfA5* arg0, Rt* arg1) {
    if (fn_8005A5AC(arg1, lbl_1_bss_58FA4) != 0) {
        Rt* sp8 = castFilter(arg1, lbl_1_bss_58FA4);
        keepRef(sp8);
        ArgObj* aobj = (ArgObj*)sp8;
        if (aobj->f2C == -1) {
            fn_80166B74(arg0->fC, arg0->f10);
            fn_80166B24(arg0->fC, arg0->f10);
            fn_80112E94(arg0->f18, aobj->f18);
        } else {
            fn_80166B74(arg0->fC, arg0->f14);
            fn_80166B24(arg0->fC, arg0->f14);
            fn_80112E94(arg0->slots1C[aobj->f2C], aobj->f18);
        }
        releaseRef(sp8);
        return 1;
    }
    return 0;
}

extern "C" s32 fn_1_1EFB98(SelfA5* arg0, Rt* arg1) {
    if (fn_8005A5AC(arg1, lbl_1_bss_58FA4) != 0) {
        Rt* sp8 = castFilter(arg1, lbl_1_bss_58FA4);
        keepRef(sp8);
        ArgObj* aobj = (ArgObj*)sp8;
        if (aobj->f2C == -1) {
            s32 result = fn_8011318C(arg0->f18, aobj->f18) != -1;
            releaseRef(sp8);
            return result;
        }
        s32 result = fn_8011318C(arg0->slots1C[aobj->f2C], aobj->f18) != -1;
        releaseRef(sp8);
        return result;
    }
    return 0;
}

extern "C" void fn_1_1EFCE4(SelfA5* arg0) {
    for (;;) {
        HolderC* holder = (HolderC*)arg0->f18;
        void* obj = holder->f1C;
        s32 n = obj ? *(s32*)((char*)obj + 8) : 0;
        if (n <= 0)
            break;
        Rt* spC = 0;
        fn_8011302C(&spC, arg0->f18, 0);
        releaseRef(spC);
    }
    for (int i = 0; i < 4; i++) {
        for (;;) {
            HolderC* holder = (HolderC*)arg0->slots1C[i];
            void* obj = holder->f1C;
            s32 n = obj ? *(s32*)((char*)obj + 8) : 0;
            if (n <= 0)
                break;
            Rt* sp8 = 0;
            fn_8011302C(&sp8, holder, 0);
            releaseRef(sp8);
        }
    }
}
