// main_rel unit .text 0x65D10-0x66108: the driver constructor (fn_1_65D18)
// and its destructor (fn_1_65EC0), the per-frame release (fn_1_65FD4), the
// 0x84C0 timer helpers (fn_1_66050, fn_1_6608C) and the type-keyed flag set
// (fn_1_660B8).
//
// EQUIVALENT, not matching (see the equivalents log): same calls, argument
// values, offsets, vtable slots and branch structure as the retail
// disassembly. Register allocation and the frame layout differ.
//
// Offsets past the named fields of struct Drv (0x238..0x27C) are raw. The
// vtable slots are called by offset (slot 0x1c, 0x20, 0x2c, ...).

#include "fake_tgmath.h"
#include "rel/drv_64170.h"

#define PTR(p, o) (*(void**)((u8*)(p) + (o)))
#define WORD(p, o) (*(u32*)((u8*)(p) + (o)))
#define BYTE(p, o) (*(u8*)((u8*)(p) + (o)))
#define F32AT(p, o) (*(f32*)((u8*)(p) + (o)))
#define SLOT(vt, off) (*(void**)((u8*)(vt) + (off)))

typedef void (*VoidFn)(void*);
typedef void (*VoidFn2)(void*, void*);
typedef void (*VoidFnI)(void*, int);
typedef void* (*AllocFn)(void*, int);

extern char lbl_1_data_CEFC[];
extern void* lbl_1_bss_84C0;

extern "C" {
void fn_1_645F8(Drv* self, int arg);
void* fn_1_63FAC(void* self, void* a1, void* a2, void* a3, void* a4, void* a5,
                 void* a6, void* a7, void* a8, void* a9);
void* fn_1_6614C(u32 type);
void* fn_1_66B0C(void* mem, void* a, void* b, void* c);
void* fn_1_67360(void* mem, void* a, void* b, void* c);
void* fn_1_675D4(void* mem, void* a, void* b, void* c);
void fn_1_66994(void* p);
void fn_1_67254(void* p);
void fn_1_6754C(void* p);
void fn_1_64170(Drv* self);
void* fn_1_64108(void* a, int b);
void fn_80006E00(void* p);
void* fn_1_55B40(void* self, void* arg, int kind, unsigned char alt);
void fn_1_661D4(void* self, void* obj);
}

// Driver constructor: vtables at +0x4 and +0x30, the 0xBB8/0x3C timers, two
// copied 4-float blocks and the three sub-objects built from the type at a5.
extern "C" void* fn_1_65D18(void* self, void* a4, u32 a5, void* a6, void* a7,
                            void* a8) {
    fn_1_63FAC(self, a4, (void*)a5, a6, 0, a7, a8, 0, 0, 0);
    PTR(self, 0x4) = (void*)lbl_1_data_CEFC;
    PTR(self, 0x30) = (u8*)lbl_1_data_CEFC + 0x10;
    WORD(self, 0x244) = 0xBB8;
    WORD(self, 0x248) = 0x3C;
    BYTE(self, 0x24C) = 0;
    BYTE(self, 0x24D) = 0;
    f32* f7 = (f32*)a7;
    F32AT(self, 0x250) = f7[0];
    F32AT(self, 0x254) = f7[1];
    F32AT(self, 0x258) = f7[2];
    F32AT(self, 0x25C) = f7[3];
    f32* f8 = (f32*)a8;
    F32AT(self, 0x260) = f8[0];
    F32AT(self, 0x270) = f8[4];
    F32AT(self, 0x274) = f8[5];
    F32AT(self, 0x278) = f8[6];
    F32AT(self, 0x27C) = f8[7];

    void* mem;
    void* r0 = 0;
    void* p = fn_1_6614C(a5);
    mem = ((AllocFn)SLOT(*(void**)a4, 0x1c))(a4, 0x60);
    if (mem) {
        r0 = fn_1_66B0C(mem, a4, p, self);
    }
    PTR(self, 0x238) = r0;

    p = fn_1_6614C(a5);
    r0 = 0;
    mem = ((AllocFn)SLOT(*(void**)a4, 0x1c))(a4, 0x24);
    if (mem) {
        r0 = fn_1_67360(mem, a4, p, self);
    }
    PTR(self, 0x23C) = r0;

    p = fn_1_6614C(a5);
    r0 = 0;
    mem = ((AllocFn)SLOT(*(void**)a4, 0x1c))(a4, 0x48);
    if (mem) {
        r0 = fn_1_675D4(mem, a4, p, self);
    }
    PTR(self, 0x240) = r0;
    return self;
}

// Destructor: releases the three sub-objects in turn, then the base, and
// frees the block when flag > 0.
extern "C" void* fn_1_65EC0(void* self, int flag) {
    if (self == 0) return 0;
    PTR(self, 0x4) = (void*)lbl_1_data_CEFC;
    PTR(self, 0x30) = (u8*)lbl_1_data_CEFC + 0x10;

    void* r30 = PTR(self, 0x240);
    void* r31 = *(void**)r30;
    ((VoidFn)SLOT(PTR(r30, 0xc), 0x20))(r30);
    ((VoidFn2)SLOT(*(void**)r31, 0x2c))(r31, r30);

    void* a = PTR(self, 0x23C);
    void* b = *(void**)a;
    ((VoidFnI)SLOT(PTR(a, 0x4), 0x8))(a, -1);
    ((VoidFn2)SLOT(*(void**)b, 0x2c))(b, a);

    void* c = PTR(self, 0x238);
    void* d = *(void**)c;
    ((VoidFnI)SLOT(PTR(c, 0xc), 0x1c))(c, -1);
    ((VoidFn2)SLOT(*(void**)d, 0x2c))(d, c);

    fn_1_64108(self, 0);
    if ((short)flag > 0) fn_80006E00(self);
    return self;
}

// Per-frame release: moves the pending flag at +0x24C to +0x24D, tears the
// three sub-objects down when the owner's flag at +0x15 is clear, and counts
// the +0x248 timer down.
extern "C" void fn_1_65FD4(void* self) {
    void* owner = PTR(self, 0x7C);
    if (BYTE(owner, 0x15) == 0) {
        u8 pending = BYTE(self, 0x24C);
        BYTE(self, 0x24D) = pending;
        BYTE(self, 0x24C) = 0;
        fn_1_66994(PTR(self, 0x238));
        fn_1_67254(PTR(self, 0x23C));
        fn_1_6754C(PTR(self, 0x240));
    }
    u32 n = WORD(self, 0x248);
    if (n != 0) WORD(self, 0x248) = n - 1;
    fn_1_64170((Drv*)self);
}

// Timer compare: true while the global clock at 0x84C0 is ahead of +0x244
// and the +0x248 count is zero.
static u32 clock84C0() {
    return WORD(PTR(lbl_1_bss_84C0, 0x10), 0xc);
}

extern "C" int fn_1_66050(void* self) {
    if (clock84C0() > WORD(self, 0x244) && WORD(self, 0x248) == 0) return 1;
    return 0;
}

// Pushes +0x244 forward by the clock plus add, never backwards.
extern "C" void fn_1_6608C(void* self, u32 add) {
    u32 s = add + clock84C0();
    if (WORD(self, 0x244) < s) WORD(self, 0x244) = s;
}

// Calls fn_1_55B40 and then sets the flag from the object's bit 1.
extern "C" void* fn_1_660B8(void* self, void* arg, int kind, unsigned char alt) {
    void* r = fn_1_55B40(self, arg, kind, alt);
    fn_1_661D4(self, arg);
    return r;
}

// Thin wrapper: the driver is the object 0x30 past this sub-object.
extern "C" void fn_1_65D10(void* self, int arg) {
    fn_1_645F8((Drv*)((u8*)self - 0x30), arg);
}
