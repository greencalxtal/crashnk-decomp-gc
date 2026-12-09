// REL unit .text 0xA5ED0..0xA60F4 (5 functions + the TU's static initializer
// __sinit_rel_a5ed0_cpp at 0xA60C4, from rel/float_statics.h),
// .ctors 0x28C..0x290, .rodata 0x14D98..0x14DA0.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// An action that keeps a name read from the level table and, when the event
// byte is set, passes it with a position to fn_1_1031B8 (game audio range), so
// presumably a sound trigger. Type, member and helper names are local
// placeholders: only offsets and vtable slots are verified from the retail
// code. Vtables lbl_1_data_104A0 (derived) and lbl_1_data_104C4 (base) are
// retail .data, not defined here.
//
// 12 bytes of .bss ahead of the float statics: nothing in .text references
// them, but retail's pool puts the floats at +0xC (0x2526C..0x25278).

static unsigned char sBssPad[12];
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

struct SoundAction : Action {
    char name[256];         // 0x08
};

struct Emitter {
    u8 pad0[0x38];
    u8* transform;          // 0x38
};

struct TriggerEvent {
    u8 entered;             // 0x00
    Emitter* emitter;       // 0x04
};

extern "C" void* lbl_1_data_104A0[];
extern "C" void* lbl_1_data_104C4[];
extern "C" void* lbl_1_bss_43CDC;

extern "C" void fn_80006E00(void* ptr);
extern "C" u8 fn_1_179E94(Source* src, s32 line, s32 column);
extern "C" void fn_1_179B38(Source* src, s32 line, s32 column, char* out, s32 size);
extern "C" void fn_1_1031B8(void* audio, const char* name, void* position, s32 a, s32 b, f32 c, f32 d);

extern "C" SoundAction* fn_1_A5ED0(SoundAction* self, Allocator* allocator, Source* src, s32 line, s32 column) {
    *(void**)self = lbl_1_data_104C4;
    *(void**)self = lbl_1_data_104A0;
    self->allocator = allocator;
    self->name[0] = 0;
    if (!fn_1_179E94(src, line, column)) {
        fn_1_179B38(src, line, column, self->name, 256);
    }
    return self;
}

// base class destructor
extern "C" Action* fn_1_A5F64(Action* self, short flags) {
    if (self != 0) {
        *(void**)self = lbl_1_data_104C4;
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

static inline void DestroyAction(Action* self) {
    if (self != 0) {
        *(void**)self = lbl_1_data_104C4;
    }
}

extern "C" SoundAction* fn_1_A5FAC(SoundAction* self, short flags) {
    if (self != 0) {
        *(void**)self = lbl_1_data_104A0;
        DestroyAction(self);
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" s32 fn_1_A6008(SoundAction* self, TriggerEvent* event) {
    if (event->entered && self->name[0] != 0) {
        fn_1_1031B8(lbl_1_bss_43CDC, self->name, event->emitter->transform + 0x10, 0, 0, 1.0f, 1.0f);
    }
    return 1;
}

extern "C" void fn_1_A6070(SoundAction* self) {
    self->destruct(-1);
    self->allocator->free(self);
}
