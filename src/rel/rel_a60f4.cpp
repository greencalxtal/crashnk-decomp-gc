// REL unit .text 0xA60F4..0xA6328 (5 functions + the TU's static initializer
// __sinit_rel_a60f4_cpp at 0xA62F8, from rel/float_statics.h),
// .ctors 0x290..0x294, .rodata 0x14DA0..0x14DA8, .bss 0x25618..0x25630.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): fn_1_A60F4 is 51/53 words,
// the argument setup of the first fn_1_179E94 call emits `mr r4,r30` before
// `mr r5,r31` where retail has the two moves swapped (pure scheduling, same
// registers at the call). Every other function matches GC/2.7 exactly.
//
// A parsed action that owns two floats (0.5f by default) and compares a
// global object's value against one of them. Type, member and helper names
// are local placeholders: only offsets and vtable slots are verified from
// the retail code. Vtable lbl_1_data_104E8 (derived) and lbl_1_data_104C4
// (base) are retail .data, not defined here.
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

struct Source;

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

struct Action {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void destruct(short flags);  // vtable +0x20
    Allocator* allocator;   // 0x04
};

struct FloatAction : Action {
    f32 first;              // 0x08
    f32 second;             // 0x0C
};

struct Level3 {
    u8 pad0[0x38];
    u32 flags;              // 0x38
};

struct Level2 {
    u8 pad0[0x38];
    Level3* level3;         // 0x38
};

struct Event {
    u8 pad0[4];
    Level2* level2;         // 0x04
};

struct Virtual20 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual f32 at20(f32 value);   // vtable +0x20
};

struct Global730 {
    u8 pad0[0x98];
    Virtual20 part;         // 0x98
};

extern "C" void* lbl_1_data_104C4[];
extern "C" void* lbl_1_data_104E8[];
extern "C" Global730* lbl_1_bss_730;

extern "C" void fn_80006E00(void* ptr);
extern "C" u8 fn_1_179E94(Source* src, s32 line, s32 column);
extern "C" f32 fn_1_1798B0(Source* src, s32 line, s32 column);

extern "C" FloatAction* fn_1_A60F4(FloatAction* self, Allocator* allocator, Source* src, s32 line, s32 column) {
    *(void**)self = lbl_1_data_104C4;
    *(void**)self = lbl_1_data_104E8;
    self->allocator = allocator;
    self->first = 0.5f;
    self->second = 0.5f;
    if (!fn_1_179E94(src, line, column)) {
        self->first = fn_1_1798B0(src, line, column);
    }
    if (!fn_1_179E94(src, line, ++column)) {
        self->second = fn_1_1798B0(src, line, column);
    } else {
        self->second = self->first;
    }
    return self;
}

// base class destructor
extern "C" Action* fn_1_A61C8(Action* self, short flags) {
    if (self != 0) {
        *(void**)self = lbl_1_data_104E8;
        if (self != 0) {
            *(void**)self = lbl_1_data_104C4;
        }
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" s32 fn_1_A6224(FloatAction* self, Event* event) {
    f32 value;
    if (event->level2->level3->flags & 2) {
        value = self->first;
    } else {
        value = self->second;
    }
    f32 result = lbl_1_bss_730->part.at20(1.0f);
    return result > value;
}

extern "C" void fn_1_A62A4(FloatAction* self) {
    self->destruct(-1);
    self->allocator->free(self);
}
