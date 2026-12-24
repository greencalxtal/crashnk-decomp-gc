// ig unit .text 0x800EB7C8..0x800EBBE0: fn_800EB7C8, which fills the global
// meta table entries idx..idx+12 with their lazily created sub-objects and
// resets their flag bytes. Flags: cflags_engine (GC/2.7).
//
// Retail register quirks reproduced as-is: fn_80056B18 and fn_800A9634 get
// only the high half of an address in r4/r5 (lis without addi); the r6 passed
// to the later fn_800A9634 calls is clobbered in retail and is passed as NULL
// here. The stack vec4 stores of retail are dead and not reproduced.

#include "ig/ig_types.h"

extern "C" {
void* fn_80056674(void* meta, igS32 index);
void fn_800566BC(void* meta, const char* name, igS32 n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
igS32 fn_80056B18(void* meta, const char* name);
void* fn_800575B0(void* p);
void fn_800A978C(void);
void fn_800A9634(void* field, igF32* m, igF32* a, igF32* b);
void fn_8001F2FC(void* field, igS32 n);
extern void* lbl_802329D0;
extern void* lbl_8023E1C8;
extern void* lbl_8023EBC0;
extern void* lbl_8023EBC8;
extern void* lbl_8023E6B0;
extern void* lbl_8023E6E0;
extern void* lbl_80239A84;
extern char lbl_802132B0[];
extern igF32 lbl_801E79B8;
extern igF32 lbl_801E79BC;
}

// Return *slot, creating it from the global's +0x34 member on first use.
static void* lazy(void** slot) {
    if (*slot == 0) {
        *slot = fn_800575B0(*(void**)((igU8*)lbl_802329D0 + 0x34));
    }
    return *slot;
}

static igU32 hi(const void* p) {
    return (igU32)p & 0xFFFF0000u;
}

// 4x4 identity, row-major: one on the diagonal, zero elsewhere.
static void identity(igF32* m) {
    for (igS32 i = 0; i < 16; i++) {
        m[i] = (i % 5 == 0) ? lbl_801E79B8 : lbl_801E79BC;
    }
}

static void set_flags3(void* o) {
    *(void**)((igU8*)o + 0x3C) = lbl_80239A84;
    *((igU8*)o + 0x35) = 1;
    *((igU8*)o + 0x40) = 1;
    *((igU8*)o + 0x41) = 1;
}

static void clear26(void* o) {
    *((igU8*)o + 0x26) = 0;
}

extern "C" void fn_800EB7C8(void) {
    void* meta = lbl_8023E1C8;
    igU8* t = (igU8*)lbl_802132B0;
    igS32 idx = fn_80056B18(meta, (const char*)hi(t));
    fn_800566BC(meta, (const char*)(t + 0x1C), 0xD);

    void* o = fn_80056674(meta, idx);
    *(void**)((igU8*)o + 0x38) = lazy(&lbl_8023EBC0);

    o = fn_80056674(meta, idx + 1);
    if (lbl_80239A84 == 0) {
        fn_800A978C();
    }
    set_flags3(o);

    o = fn_80056674(meta, idx + 2);
    if (lbl_80239A84 == 0) {
        fn_800A978C();
    }
    set_flags3(o);

    o = fn_80056674(meta, idx + 3);
    *(void**)((igU8*)o + 0x38) = lazy(&lbl_8023EBC8);

    o = fn_80056674(meta, idx + 4);
    *(void**)((igU8*)o + 0x38) = lazy(&lbl_8023E6B0);

    o = fn_80056674(meta, idx + 5);
    *(void**)((igU8*)o + 0x38) = lazy(&lbl_8023E6E0);
    *((igU8*)o + 0x34) = 1;

    o = fn_80056674(meta, idx + 6);
    igF32 m[16];
    identity(m);
    fn_800A9634(o, m, (igF32*)hi(&lbl_801E79BC), &lbl_801E79B8);

    o = fn_80056674(meta, idx + 7);
    clear26(o);
    o = fn_80056674(meta, idx + 8);
    clear26(o);

    o = fn_80056674(meta, idx + 9);
    identity(m);
    fn_800A9634(o, m, (igF32*)hi(&lbl_801E79B8), 0);
    clear26(o);

    o = fn_80056674(meta, idx + 10);
    identity(m);
    fn_800A9634(o, m, (igF32*)hi(&lbl_801E79B8), 0);
    clear26(o);

    o = fn_80056674(meta, idx + 11);
    fn_8001F2FC(o, 1);
    clear26(o);

    o = fn_80056674(meta, idx + 12);
    fn_8001F2FC(o, 1);
    clear26(o);

    fn_80056738(meta, (const char*)(t + 0x134), (const char*)(t + 0x168),
                (const char*)(t + 0x19C), idx);
}
