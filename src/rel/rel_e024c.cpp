// REL unit .text 0xE024C..0xE0764 (weapons: proximity scan over the item list).
//
// fn_1_E024C forwards to the object's vtable slot 0x28 and returns 1.
// fn_1_E0280 walks every entry of the lbl_1_bss_967C list matching the filter
// (mask 4, id 0xFF) through the VV range helpers fn_1_2D79C/fn_1_2B4A0: for
// each object other than a2 whose +0x88 bit 0x13 is clear, it measures the
// distance between self+0xC..+0x14 and obj+0x10..+0x18, normalises it and
// calls self's vtable slot 0x1C when it is under the radius. It then redoes
// the scan with filter mask 0x10 and the radius grown by 1580C, calling slot
// 0x20 without the object argument. The normalised vector and several other
// blocks are written to the frame but never passed anywhere, as in retail.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0e024c.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct Node {
    Node* next;    // 0x00
    u8 pad4[4];
    void* obj;     // 0x08
    u8 padC[4];
    Node* limit;   // 0x10
};

struct Range {
    Node* head;    // 0x00
    Node* cur;     // 0x04
    u32 mask;      // 0x08
    u8 id;         // 0x0C
    u8 padD[3];
};

struct Item {
    u8 pad0[8];
    u8 id;         // 0x08
    u8 pad9[7];
    f32 x;         // 0x10
    f32 y;         // 0x14
    f32 z;         // 0x18
    u8 pad1C[0x38 - 0x1C];
    u32 f38;       // 0x38
    u8 pad3C[0x88 - 0x3C];
    void* f88;     // 0x88
};

struct Vtbl {
    u8 pad0[0x1C];
    void (*fn1C)(void* self, void* obj);  // 0x1C
    void (*fn20)(void* self);             // 0x20
};

struct Self {
    u8 pad0[4];
    Vtbl* vt;      // 0x04
    u8 pad8[4];
    f32 x;         // 0x0C
    f32 y;         // 0x10
    f32 z;         // 0x14
};

extern "C" {
extern void* lbl_1_bss_967C;
extern f32 lbl_1_rodata_157F0;
extern f32 lbl_1_rodata_15808;
extern f32 lbl_1_rodata_1580C;

void fn_1_2D79C(void* range, void* list, s32 mask, u8 id);
void fn_1_2B4A0(void** out, Node* n);
u8 fn_1_C15BC(void* self, s32 bit);
#include "fake_tgmath.h"

u32 fn_1_E024C(void* self, void* obj) {
    (*(void (**)(void*))(*(char**)((char*)obj + 4) + 0x28))(obj);
    return 1;
}

void fn_1_E0280(Self* self, Item* a2, f32 radius) {
    Range range;
    Node* limit;
    f32 threshold = radius;

    fn_1_2D79C(&range, lbl_1_bss_967C, 4, 0xFF);
    fn_1_2B4A0((void**)&limit, range.head);
    while (range.cur != limit) {
        Item* o = (Item*)range.cur->obj;
        if (o != a2 && !fn_1_C15BC(o->f88, 0x13)) {
            f32 dx = self->x - o->x;
            f32 dy = self->y - o->y;
            f32 dz = self->z - o->z;
            f32 d2 = dx * dx + dy * dy + dz * dz;
            if (d2 > lbl_1_rodata_157F0)
                d2 = sqrtf(d2);
            f32 inv = lbl_1_rodata_15808 / d2;
            dx *= inv;
            dy *= inv;
            dz *= inv;
            if (d2 < threshold)
                self->vt->fn1C(self, o);
        }
        range.cur = range.cur->next;
        while (range.cur != limit) {
            Item* o = (Item*)range.cur->obj;
            if (range.mask == 0xFFFFFFFF)
                break;
            if (range.mask & o->f38)
                break;
            if (range.id == o->id)
                break;
            range.cur = range.cur->next;
        }
    }

    fn_1_2D79C(&range, lbl_1_bss_967C, 0x10, 0xFF);
    fn_1_2B4A0((void**)&limit, range.head);
    threshold += lbl_1_rodata_1580C;
    while (range.cur != limit) {
        Item* o = (Item*)range.cur->obj;
        f32 dx = self->x - o->x;
        f32 dy = self->y - o->y;
        f32 dz = self->z - o->z;
        f32 d2 = dx * dx + dy * dy + dz * dz;
        if (d2 > lbl_1_rodata_157F0)
            d2 = sqrtf(d2);
        f32 inv = lbl_1_rodata_15808 / d2;
        dx *= inv;
        dy *= inv;
        dz *= inv;
        if (d2 < threshold)
            self->vt->fn20(self);
        range.cur = range.cur->next;
        while (range.cur != limit) {
            Item* o2 = (Item*)range.cur->obj;
            if (range.mask == 0xFFFFFFFF)
                break;
            if (range.mask & o2->f38)
                break;
            if (range.id == o2->id)
                break;
            range.cur = range.cur->next;
        }
    }
}
}
