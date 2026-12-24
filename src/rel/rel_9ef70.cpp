// REL unit .text 0x9EF70..0x9F420 (was auto/tu_09ef70): the kart object's
// 8-slot list (+8..+0x27 of the owner) and the per-slot physics helpers.
//
// - fn_1_9EF70: insert obj in the first free slot, reset it (fn_1_9F190).
// - fn_1_9EFC0: remove obj from the list, shift the tail down, then lower
//   the +0x18 counter of every slot that is above obj's.
// - fn_1_9F060 / fn_1_9F090: vtable calls on owner+0x28 (slot 3 / slot 4).
// - fn_1_9F0C0: per-frame walk: fn_1_9F420 per live slot, fn_1_9FC88, then
//   the flagged-slot pass (restarts at index 1 after each hit, as retail).
// - fn_1_9F190: reset the slot object (+0x15..+0x6C), then the optional
//   fn_1_197F88 lookup of its start cell (+0x1C/+0x20).
// - fn_1_9F264: per-slot speed sample: the step counter (+0x24), the peak
//   counter (+0x2C) and the fn_1_80334 announce, then the derived floats.
//
// Field offsets and call argument counts come from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_09ef70.s). The unit is EQUIVALENT, not
// matching (docs/EQUIVALENT.md): the list walks and the float tail are the
// same instructions, but mwcc keeps the loop counters and the float
// temporaries in other registers.

typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))
#define SLOT(self, i) PTR(self, 8 + 4 * (i))

extern "C" {

extern void* lbl_1_bss_27C0;
extern void* lbl_1_bss_1ED2C;
extern void* lbl_1_bss_9A2C;
extern f32 lbl_1_rodata_14CE0; /* 0.0f */
extern f32 lbl_1_rodata_14CE4; /* 0.8f */

void fn_1_9F420(void* self, void* obj);
void fn_1_9FC88(void* self);
void fn_1_A00D4(void* obj);
void fn_1_306D8(void* a, void* b, s32 c, s32 d);
u8 fn_1_197F88(void* a, void* b, void* c, void* d);
f32 fn_1_1978E4(s32 a, s32 b, s32 c);
void fn_1_80334(void* a, void* b, void* c, void* d, void* e);

void fn_1_9F190(void* self, void* obj);

/* Slot reset: clears the slot object (+0x15..+0x6C) and, when the owner's
   +4 pointer is set, looks up its start cell with fn_1_197F88 (+0x1C/+0x20).
   Retail passes that +4 pointer as the first argument. */
void fn_1_9F190(void* self, void* obj) {
    U8(obj, 0x15) = 0;
    S32(obj, 0x18) = 8;
    S32(obj, 0x1C) = -1;
    S32(obj, 0x20) = -1;
    S32(obj, 0x6C) = 0;
    S32(obj, 0x24) = 0;
    F32(obj, 0x28) = lbl_1_rodata_14CE0;
    S32(obj, 0x2C) = 1;
    F32(obj, 0x30) = lbl_1_rodata_14CE0;
    F32(obj, 0x34) = lbl_1_rodata_14CE0;
    F32(obj, 0x38) = lbl_1_rodata_14CE0;
    F32(obj, 0x3C) = lbl_1_rodata_14CE0;
    F32(obj, 0x40) = lbl_1_rodata_14CE0;
    F32(obj, 0x44) = lbl_1_rodata_14CE0;
    U8(obj, 0x48) = 0;
    U8(obj, 0x49) = 0;
    S32(obj, 0x4C) = 0;
    for (s32 i = 0; i < 7; i++) {
        S32(obj, 0x50 + 4 * i) = 0;
    }
    void* p = PTR(self, 4);
    if (p != 0) {
        s32 spC;
        s32 sp8;
        if (fn_1_197F88(p, (u8*)obj + 8, &spC, &sp8)) {
            S32(obj, 0x1C) = spC;
            S32(obj, 0x20) = sp8;
        }
    }
}

/* Insert obj into the first free slot, or do nothing when all 8 are taken. */
void fn_1_9EF70(void* self, void* obj) {
    for (s32 i = 0; i < 8; i++) {
        if (SLOT(self, i) == 0) {
            SLOT(self, i) = obj;
            fn_1_9F190(self, obj);
            return;
        }
    }
}

/* Remove obj from the slot list, then lower the counters of the slots above it. */
void fn_1_9EFC0(void* self, void* obj) {
    for (s32 i = 0; i < 8; i++) {
        if (SLOT(self, i) == obj) {
            /* shift the tail down; retail stops at slot 6 and clears slot 7 */
            for (s32 j = i; j < 7; j++) {
                SLOT(self, j) = SLOT(self, j + 1);
            }
            SLOT(self, 7) = 0;
            goto counters;
        }
    }
counters:
    for (s32 i = 0; i < 8; i++) {
        void* s = SLOT(self, i);
        if (s != 0 && S32(s, 0x18) > S32(obj, 0x18)) {
            S32(s, 0x18) = S32(s, 0x18) - 1;
        }
    }
}

/* owner+0x28 -> object; object+4 -> vtable-like table; slot at +0xC. */
typedef struct MethodTable {
    void* m0;
    void* m1;
    void* m2;
    void (*m3)(void*, s32, s32, void*, void*);
    void (*m4)(void*, void*, void*);
} MethodTable;

typedef struct MethodHolder {
    s32 unk0;
    MethodTable* vt;
} MethodHolder;

/* Retail never touches r4-r7: the caller's extra arguments reach m3 as they are. */
void fn_1_9F060(void* self, s32 b, s32 c, void* d, void* e) {
    MethodHolder* o = (MethodHolder*)PTR(self, 0x28);
    o->vt->m3(o, b, c, d, e);
}

/* Same as fn_1_9F060 with the slot at +0x10; r4/r5 are forwarded (fn_1_8BB00 passes two buffers). */
void fn_1_9F090(void* self, void* a, void* b) {
    MethodHolder* o = (MethodHolder*)PTR(self, 0x28);
    o->vt->m4(o, a, b);
}

/* Per-frame list walk. */
void fn_1_9F0C0(void* self) {
    for (s32 i = 0; i < 8; i++) {
        void* s = SLOT(self, i);
        if (s == 0) {
            break;
        }
        fn_1_9F420(self, s);
    }
    fn_1_9FC88(self);
    for (s32 i = 0; i < 8; i++) {
        void* s = SLOT(self, i);
        if (s != 0 && U8(s, 0x48) != 0) {
            U8(s, 0x48) = 0;
            fn_1_A00D4(s);
            void* p = PTR(s, 4);
            fn_1_306D8(lbl_1_bss_9A2C, p, (S32(p, 0x38) >> 1) & 1, S32(s, 0x2C));
            /* retail restarts the scan at index 1 (index 0 was just handled) */
            i = 0;
        }
    }
}

/* Speed sample for one slot: idx/val are stored at +0x1C/+0x20 at the end. */
void fn_1_9F264(void* self, void* obj, s32 arg2, s32 idx, s32 val) {
    void* p = PTR(self, 4);
    void* arr = PTR(p, 0x10);
    f32 v = fn_1_1978E4(S32(arr, idx * 4), val, arg2);
    if (v >= lbl_1_rodata_14CE0) {
        f32 old = F32(obj, 0x28);
        f32 win = F32(self, 0x2C);
        f32 thr = lbl_1_rodata_14CE4 * win;
        if ((v - old) > thr) {
            S32(obj, 0x24) = S32(obj, 0x24) - 1;
        } else if ((old - v) > thr) {
            S32(obj, 0x24) = S32(obj, 0x24) + 1;
            if (S32(obj, 0x24) > S32(obj, 0x2C)) {
                S32(obj, 0x2C) = S32(obj, 0x24);
                F32(obj, 0x30) = lbl_1_rodata_14CE0;
                F32(obj, 0x34) = lbl_1_rodata_14CE0;
                void* g = lbl_1_bss_27C0;
                if (S32(g, 0x58) != 11 && S32(g, 0x124) != 7 && U8(obj, 0x15) == 0 &&
                    S32(g, 0x4C) != 0 && S32(obj, 0x24) > S32(g, 0x4C)) {
                    U8(obj, 0x15) = 1;
                    fn_1_80334(lbl_1_bss_1ED2C, PTR(g, 0x50), PTR(g, 0x54), PTR(g, 0x58), PTR(obj, 4));
                }
                U8(obj, 0x48) = 1;
            }
        }
        F32(obj, 0x28) = v;
        F32(obj, 0x38) = win * (f32)S32(obj, 0x24) + v;
        F32(obj, 0x30) = v / win;
        F32(obj, 0x40) = F32(obj, 0x38);
        U8(obj, 0x49) = 0;
    }
    S32(obj, 0x1C) = idx;
    S32(obj, 0x20) = val;
}

} /* extern "C" */
