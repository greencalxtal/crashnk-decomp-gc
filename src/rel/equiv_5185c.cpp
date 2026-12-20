// REL unit .text 0x5185C..0x51B10 (file offsets 0x51958..0x51C0C, 692 B):
// three functions around a 0x48-byte node that is owned by a manager object
// (the node's first word is the owner, and the owner's vtable does the
// allocation and release):
//
// - fn_1_5185C (hot/cold census: cold): constructor. Allocates the node
//   through owner->vt[+0x1C](owner, 0x48), stores the owner at +0x0, sets the
//   two float fields and the flags to zero, attaches the sub-object from
//   fn_1_8AEF4(owner, 1, 1, 0) at +0x4 and a 0xC-byte child (owner->vt+0x1C
//   with size 0xC, initialised by fn_1_B5940) at +0x40. Returns the node, or 0
//   when the allocation fails.
// - fn_1_5194C (cold): release. Frees the child at +0x40 (fn_1_B5954, then the
//   owner's vt[+0x2C] with the child), frees +0x4 through fn_1_8AF68, then
//   gives the node itself back through the owner's vt[+0x2C].
// - fn_1_519C8 (hot): per-frame gauge update. +0x44 is cur/max while max > 0.
//   The sub-object at +0x4 supplies a mode word at +0x3E0 and a value via
//   fn_1_94320. A value <= 0 clears +0x8; modes 5/6 add the s32 counter at
//   lbl_1_bss_84C0->+4->+8 divided by 1000 (clamped to +0xC); modes 1/13 pull
//   +0x8 towards fn_1_94320's value by 0.4; any other mode clears +0x8.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, argument values,
// vtable slots, field offsets and float constants as the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_05185c.s). The only differences are the
// register allocation and the instruction scheduling that mwcc picks.
//
// Retail facts this code depends on:
// - the counter in fn_1_519C8 is converted with the magic-double trick
//   (2^52 + 2^31 at lbl_1_rodata_145F0); the result is exactly (f32)(s32)I,
//   so the port uses a plain int-to-float conversion.
// - fn_1_5194C reads self->+0 with no null test after the guarded block, so a
//   null self faults on retail as well; the port keeps that order.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define F32(p, o) (*(f32*)((u8*)(p) + (o)))
#define S32(p, o) (*(s32*)((u8*)(p) + (o)))
#define U8(p, o) (*(u8*)((u8*)(p) + (o)))
#define U32(p, o) (*(u32*)((u8*)(p) + (o)))
#define PTR(p, o) (*(void**)((u8*)(p) + (o)))
// vtable slot at byte offset `slot` (4-byte pointers, slot / 4 indexes)
#define VFN(o, slot) ((*(void***)(o))[(slot) / 4])

extern "C" void* lbl_1_bss_84C0;
extern "C" f32 lbl_1_rodata_145E0;   // 0.0f
extern "C" f32 lbl_1_rodata_145E4;   // 1000.0f
extern "C" f32 lbl_1_rodata_145E8;   // 0.4f

extern "C" f32 fn_1_94320(void* obj);
extern "C" void* fn_1_8AEF4(void* a, u8 b, s32 c, s32 d);
extern "C" void fn_1_8AF68(void* obj);
extern "C" void* fn_1_B5940(void* obj, void* owner);
extern "C" void* fn_1_B5954(void* obj, s32 flags);

// fn_1_5185C: node constructor. Returns the node, or 0 when allocation fails.
extern "C" void* fn_1_5185C(void* self) {
    void* node = ((void* (*)(void*, s32))VFN(self, 0x1C))(self, 0x48);
    if (node == 0) {
        return 0;
    }

    PTR(node, 0x00) = self;
    F32(node, 0x08) = lbl_1_rodata_145E0;
    F32(node, 0x0C) = lbl_1_rodata_145E0;
    U8(node, 0x10) = 0;
    S32(node, 0x14) = 0;
    S32(node, 0x18) = 0;
    S32(node, 0x1C) = 0;
    S32(node, 0x20) = 0;
    S32(node, 0x24) = 0;
    U8(node, 0x28) = 0;
    U8(node, 0x29) = 0;
    U8(node, 0x2A) = 0;
    S32(node, 0x2C) = 0;
    S32(node, 0x30) = 0;
    S32(node, 0x34) = 0;
    U8(node, 0x38) = 0;
    S32(node, 0x3C) = 0;
    F32(node, 0x44) = lbl_1_rodata_145E0;

    PTR(node, 0x04) = fn_1_8AEF4(self, 1, 1, 0);

    void* child = ((void* (*)(void*, s32))VFN(self, 0x1C))(self, 0x0C);
    if (child != 0) {
        PTR(node, 0x40) = fn_1_B5940(child, self);
    } else {
        PTR(node, 0x40) = 0;
    }
    return node;
}

// fn_1_5194C: node release. The child at +0x40 is released first, then +0x4,
// then the node itself through the owner's vtable slot +0x2C.
extern "C" void fn_1_5194C(void* self) {
    if (self != 0) {
        void* child = PTR(self, 0x40);
        fn_1_B5954(child, -1);
        void* childOwner = *(void**)child;
        ((void (*)(void*, void*))VFN(childOwner, 0x2C))(childOwner, child);
        fn_1_8AF68(PTR(self, 0x04));
    }
    void* owner = PTR(self, 0x00);
    ((void (*)(void*, void*))VFN(owner, 0x2C))(owner, self);
}

// fn_1_519C8: per-frame gauge update. `st` is the node: +0x4 sub-object,
// +0x8 current value, +0xC maximum, +0x44 ratio of current to maximum.
extern "C" void fn_1_519C8(void* st) {
    if (F32(st, 0x0C) > lbl_1_rodata_145E0) {
        F32(st, 0x44) = F32(st, 0x08) / F32(st, 0x0C);
    }

    void* sub = PTR(st, 0x04);
    f32 level = fn_1_94320(sub);
    if (!(level > lbl_1_rodata_145E0)) {
        F32(st, 0x08) = lbl_1_rodata_145E0;
        return;
    }

    s32 mode = S32(sub, 0x3E0);
    if (mode == 5 || mode == 6) {
        // elapsed counter lbl_1_bss_84C0->+4->+8, s32, scaled by 1000.0f
        void* q = PTR(lbl_1_bss_84C0, 0x04);
        f32 step = (f32)S32(q, 0x08) / lbl_1_rodata_145E4;
        f32 sum = F32(st, 0x08) + step;
        f32 cap = F32(st, 0x0C);
        F32(st, 0x08) = (sum >= cap) ? cap : sum;
    } else if (mode == 1 || mode == 13) {
        f32 cur = F32(st, 0x08);
        f32 target = fn_1_94320(sub);
        F32(st, 0x08) = lbl_1_rodata_145E8 * (cur - target) + target;
    } else {
        F32(st, 0x08) = lbl_1_rodata_145E0;
    }
}
