// REL unit .text 0xA6348..0xA6560 (3 functions + the TU's static initializer
// __sinit_rel_a6348_cpp at 0xA6530, from rel/float_statics.h),
// .ctors 0x294..0x298, .bss 0x259D0..0x259E8.
//
// A handler object (same base family as rel_a5b54.cpp: allocator at +4).
// fn_1_A63A4 checks a global's state word, then tests two fixed id lists
// against a handle: the 18 ids of the first list must all be absent, the
// 21 ids of the second are released when present. The id lists are constant
// tables copied to the stack at entry (the aggregate copies own no .rodata:
// the tables live in the auto unit at .rodata 0x14DA8/0x14DF0).
// Type, member and helper names are local placeholders: only offsets and
// vtable slots are verified from the retail code.
//
// vtable lbl_1_data_10510 (0x24 bytes of retail .data, not defined here):
//     +08 fn_1_A64DC  +0C fn_1_A3B14  +10 fn_1_A3B10  +14 fn_1_A63A4
//     +18 fn_1_A36F8  +1C fn_1_A3774  +20 fn_1_A6348
// The second store in fn_1_A6348 is the base-class vtable lbl_1_data_104C4.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

// 12 bytes of .bss ahead of the float statics: nothing in .text references
// them, but retail's pool puts the floats at +0xC.
static unsigned long sUnknown[3];

#include "rel/float_statics.h"

typedef signed long s32;
typedef unsigned long u32;
typedef unsigned char u8;
typedef float f32;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* alloc(u32 size);   // vtable +0x1C
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void free(void* ptr);    // vtable +0x2C
};

struct Base {
    virtual void v0();              // +0x08
    virtual void v1();              // +0x0C
    virtual void v2();              // +0x10
    virtual void v3();              // +0x14
    virtual void v4();              // +0x18
    virtual void v5();              // +0x1C
    virtual void v6(s32 flags);     // +0x20
};

struct Handler : Base {
    Allocator* allocator;           // 0x04
};

struct Object {
    u8 pad0[0x38];
    u8* unk38;                      // 0x38
};

struct Arg {
    u8 unk0;                        // 0x00
    Object* unk4;                   // 0x04
};

struct Global {
    u8 pad0[0x124];
    s32 unk124;                     // 0x124
};

struct Ids18 { s32 v[18]; };
struct Ids21 { s32 v[21]; };

extern "C" void* lbl_1_data_104C4[];
extern "C" void* lbl_1_data_10510[];
extern "C" Global* lbl_1_bss_27C0;
extern "C" Ids18 lbl_1_rodata_14DA8;
extern "C" Ids21 lbl_1_rodata_14DF0;

extern "C" void fn_80006E00(void* ptr);
extern "C" u8 fn_1_C15BC(void* handle, s32 id);
extern "C" void fn_1_C1604(void* handle, s32 id, s32 arg);

extern "C" Handler* fn_1_A6348(Handler* self, short flags) {
    if (self != 0) {
        *(void**)self = lbl_1_data_10510;
        if (self != 0) {
            *(void**)self = lbl_1_data_104C4;
        }
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" u8 fn_1_A63A4(Handler* self, Arg* arg) {
    void* handle = *(void**)(arg->unk4->unk38 + 0x88);
    u32 i;
    if (lbl_1_bss_27C0->unk124 != 6) {
        return 0;
    }
    Ids18 ids = lbl_1_rodata_14DA8;
    for (i = 0; i < 18; i++) {
        if (fn_1_C15BC(handle, ids.v[i])) {
            return 0;
        }
    }
    Ids21 ids2 = lbl_1_rodata_14DF0;
    for (i = 0; i < 21; i++) {
        if (fn_1_C15BC(handle, ids2.v[i])) {
            fn_1_C1604(handle, ids2.v[i], 0);
        }
    }
    return 1;
}

extern "C" void fn_1_A64DC(Handler* self) {
    self->v6(-1);
    self->allocator->free(self);
}
