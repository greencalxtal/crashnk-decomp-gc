// REL unit .text 0xA5B54..0xA5ED0 (5 functions + the TU's static initializer
// __sinit_rel_a5b54_cpp at 0xA5EA0, from rel/float_statics.h),
// .ctors 0x288..0x28C, .bss 0x24EF0..0x24EFC.
//
// A delayed box trigger: a subclass of rel_a48a0.cpp's BoxItem (vtable
// lbl_1_data_10478). Enabling or disabling it posts an event (type 17) at
// once, but the base class's enabled flag only follows after a per-direction
// delay. Type, member and helper names are local placeholders: only offsets
// and vtable slots are verified from the retail code.
//
// vtable lbl_1_data_10478 (0x28 bytes of retail .data, not defined here):
//     +08 fn_1_A5E68  +0C fn_1_A45C0  +10 fn_1_A5CE0  +14 fn_1_A5D8C
//     +18 fn_1_A36F4  +1C fn_1_A4724  +20 fn_1_A4924  +24 fn_1_A5C5C
//
// .rodata 0x14D88..0x14D98 (0.0f, 0.001f, the u32-to-double bias) belongs to
// this unit.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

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

struct Group;
struct Source;
struct Collision;

struct ItemBase {
    Allocator* allocator;   // 0x00
};

struct Item : ItemBase {
    virtual void release();             // +0x08
    virtual void v1(void* arg);         // +0x0C
    virtual void update();              // +0x10
    virtual void setEnabled(u8 flag);   // +0x14
    virtual void v4();                  // +0x18
    virtual void v5(void* object);      // +0x1C
    virtual void load(const char* name); // +0x20
    virtual ~Item();                    // +0x24
    Group* group;           // 0x08
    u8 enabled;             // 0x0C
    u32 mask;               // 0x10
};

struct BoxItem : Item {
    Collision* collision;   // 0x14
};

struct DelayItem : BoxItem {
    u8 target;              // 0x18
    u8 applied;             // 0x19
    f32 timer;              // 0x1C
    s32 id;                 // 0x20
    f32 onDelay;            // 0x24
    f32 offDelay;           // 0x28
    virtual ~DelayItem();
};

extern "C" void* lbl_1_data_1D70[];
extern "C" void* lbl_1_data_1D54[];
extern "C" void* lbl_1_data_37C8[];

struct EventBase {
    Allocator* allocator;
    void* vtable;
    unsigned short type;
    EventBase(Allocator* a, unsigned short t) : allocator(a) { vtable = lbl_1_data_1D70; type = t; }
};

struct EventMid : EventBase {
    EventMid(Allocator* a, unsigned short t) : EventBase(a, t) { vtable = lbl_1_data_1D54; }
};

struct SwitchEvent : EventMid {
    s32 id;                 // 0x0C
    u8 flag;                // 0x10
    SwitchEvent(Allocator* a, s32 i, u8 f) : EventMid(a, 17) { vtable = lbl_1_data_37C8; id = i; flag = f; }
    void* operator new(unsigned long size, Allocator* a) { return a->alloc(size); }
};

// time step of the current frame, in milliseconds
struct Clock {
    u8 pad0[8];
    u32 elapsed;            // 0x08
};

struct Global84C0 {
    u8 pad0[4];
    Clock* clock;           // 0x04
};

extern "C" Global84C0* lbl_1_bss_84C0;
extern "C" void* lbl_1_bss_237EC;
extern "C" void* lbl_1_bss_48F78;
extern "C" void* lbl_1_data_10428[10];
extern "C" void* lbl_1_data_10478[10];

extern "C" void fn_80006E00(void* ptr);
extern "C" Item* fn_1_A4578(Item* self, short flags);
extern "C" void fn_1_A45EC(Item* self, u8 flag);
extern "C" BoxItem* fn_1_A48A0(BoxItem* self, Allocator* allocator, Group* group, Source* src, s32 line);
extern "C" void fn_1_A4FC0(BoxItem* self);
extern "C" void fn_1_13A6D8(Collision* collision);
extern "C" void fn_1_1698D0(void* a, EventBase* e);
extern "C" void fn_1_179B38(Source* src, s32 line, s32 column, char* out, s32 size);
extern "C" u8 fn_1_179E94(Source* src, s32 line, s32 column);
extern "C" f32 fn_1_1798B0(Source* src, s32 line, s32 column);
extern "C" s32 fn_1_A1B60(void* a, const char* name);

extern "C" DelayItem* fn_1_A5B54(DelayItem* self, Allocator* allocator, Group* group, Source* src, s32 line) {
    char name[256];
    fn_1_A48A0(self, allocator, group, src, line);
    *(void**)((u8*)self + 4) = lbl_1_data_10478;
    self->target = 1;
    self->applied = 1;
    self->timer = 0.0f;
    self->id = -1;
    self->onDelay = 0.0f;
    self->offDelay = 0.0f;
    fn_1_179B38(src, line, 3, name, 256);
    self->id = fn_1_A1B60(lbl_1_bss_237EC, name);
    if (!fn_1_179E94(src, line, 4)) {
        self->onDelay = fn_1_1798B0(src, line, 4);
    }
    if (!fn_1_179E94(src, line, 5)) {
        self->offDelay = fn_1_1798B0(src, line, 5);
    } else {
        self->offDelay = self->onDelay;
    }
    return self;
}

// the base class destructor of rel_a48a0.cpp, inlined here with its own
// null check
static inline void DestroyBox(BoxItem* self) {
    if (self != 0) {
        *(void**)((u8*)self + 4) = lbl_1_data_10428;
        if (self->collision != 0) {
            fn_1_13A6D8(self->collision);
        }
        fn_1_A4578(self, 0);
    }
}

extern "C" DelayItem* fn_1_A5C5C(DelayItem* self, short flags) {
    if (self != 0) {
        *(void**)((u8*)self + 4) = lbl_1_data_10478;
        DestroyBox(self);
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" void fn_1_A5CE0(DelayItem* self) {
    f32 dt = 0.001f * lbl_1_bss_84C0->clock->elapsed;
    if (self->applied != self->target) {
        if (dt >= self->timer) {
            self->applied = self->target;
            fn_1_A45EC(self, self->applied);
            self->timer = 0.0f;
        } else {
            self->timer -= dt;
        }
    }
    fn_1_A4FC0(self);
}

// allocator must be declared ahead of id: it decides which one gets r28
extern "C" void fn_1_A5D8C(DelayItem* self, u8 flag) {
    if (self->target != flag) {
        Allocator* allocator;
        s32 id = self->id;
        if (id != -1) {
            allocator = self->allocator;
            fn_1_1698D0(lbl_1_bss_48F78, new (allocator) SwitchEvent(allocator, id, flag));
        }
        self->target = flag;
        self->timer = flag ? self->onDelay : self->offDelay;
    }
}

extern "C" void fn_1_A5E68(DelayItem* self) {
    delete self;
}
