// Only .text 0x1E92BC..0x1E933C; the neighbours live in other units.
// REL unit .text 0x1E8FEC..0x1E9718: one-field meta setup plus the
// double-buffered slot pair at +0x34/+0x38 (selected by the
// lbl_1_bss_58960 toggle): lazy creation through
// fn_800DE390(fn_8005A8B4), slot-0x54/0xDC forwards, the indexed
// slot-0x60/0x64 calls, the fn_800D84C8 copy loops seeded by
// slot-0x58, and the current-reference swaps into +0xC. Verified
// against the retail disassembly. Type and member names are
// placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments verified against the retail disassembly; GC/2.7
// register allocation/scheduling differs (see the fuzzy rows).

#include "ig/ig_vtable_header.h"

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct Rt {
    void** vt;
    u32 rc;
};

struct Glob {
    u8 pad00[0x34];
    void* at34;       // +0x34
};

struct SlotObj {
    u8 pad00[0xC];
    s32 fC;           // +0x0C (count for the copy loops)
    u8 pad10[0x14 - 0x10];
    u32 f14;          // +0x14
};

struct Arg94E8 {
    u8 pad00[0xC];
    Rt* fC;           // +0x0C
    u32 f10;          // +0x10
    s32 f14;          // +0x14
    s32 f18;          // +0x18
    s32 f1C;          // +0x1C
};

struct Self8F {
    u8 pad00[0xC];
    Rt* fC;           // +0x0C
    u8 pad10[0x34 - 0x10];
    Rt* f34;          // +0x34
    Rt* f38;          // +0x38
};

struct Vt54 {
    IG_MWCC_VT_HEADER();
    // 22 dummies put slot60 at vtable offset 0x60 (8 + 4 * 22).
    virtual void d00(); virtual void d01(); virtual void d02(); virtual void d03(); virtual void d04(); virtual void d05(); virtual void d06(); virtual void d07(); virtual void d08(); virtual void d09(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21();
    virtual void slot60(s32 a);  // +0x60
    virtual void slot64(s32 a);  // +0x64
};
struct VtDCA {
    u8 pad000[0xDC];
    s32 (*slotDC)(void* self, s32 a, s32 b, s32 c, s32 d); // +0xDC
};

struct Vt90 {
    u8 pad000[0x90];
    void (*slot90)(void* self, s32 a, s32 b, s32 c);       // +0x90
    void (*slot94)(void* self, s32 a, void* b);            // +0x94
    void* (*slot98)(void* self, s32 a);                    // +0x98
};

extern "C" {
void fn_800590E4(void* p);
void* fn_8005A8B4(void* self);
Rt* fn_800DE390(void* a);
void fn_800D84C8(void* a, s32 b, void* c, s32 d, void* e);
void fn_8008E524(void* a);
void fn_8008E8B8(void* a, s32 b);
s32 fn_80056B18(void* meta, const char* name);
void fn_800566BC(void* meta, const char* name, int n);
void* fn_80056674(void* meta, s32 idx);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
void* fn_800575B0(void* p);
extern Glob* lbl_802329D0;
extern void* lbl_1_bss_58950;
extern void* lbl_8023ADA8;
extern char lbl_1_data_2A498[];
extern s32 lbl_1_bss_58960;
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

static inline Rt* currentSlot(Self8F* arg0) {
    return *(Rt**)((char*)arg0 + lbl_1_bss_58960 * 4 + 0x34);
}

static inline void swapfeC(Self8F* arg0) {
    Rt* cur = currentSlot(arg0);
    keepRef(cur);
    releaseRef(arg0->fC);
    arg0->fC = cur;
}

extern "C" void fn_1_1E8FEC();

extern "C" s32 fn_1_1E90B8(Self8F* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

extern "C" s32 fn_1_1E9238(Self8F* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

extern "C" void fn_1_1E92BC(Self8F* arg0) {
    Rt* obj = currentSlot(arg0);
    ((Vt54*)obj)->slot60(lbl_1_bss_58960 * 4);
}

extern "C" void fn_1_1E92FC(Self8F* arg0) {
    Rt* obj = currentSlot(arg0);
    ((Vt54*)obj)->slot64(lbl_1_bss_58960 * 4);
}

extern "C" void fn_1_1E933C(Self8F* arg0, s32 arg1);

extern "C" void fn_1_1E9438();

extern "C" void fn_1_1E9454(Self8F* arg0, s32 arg1);

extern "C" void fn_1_1E94E8(Self8F* arg0, Arg94E8* arg1);
