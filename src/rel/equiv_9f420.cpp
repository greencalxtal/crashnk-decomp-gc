// REL unit .text 0x9F420..0x9F92C (hot census function, Kart physics): the
// per-frame timing/position update of one race split entry: initialises the
// entry from the track section list, walks the split list with the
// fn_1_197xxx iterator, tracks the best/worst lap counters, integrates the
// segment timer and hands the entry to fn_1_9F92C.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md):
// - fn_1_9F420: same calls, field offsets and float updates as retail; mwcc
//   schedules the int-to-float conversions and the compare/branch pairs
//   differently.
//
// Every call argument count and every field offset below was read from the
// retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_09ef70.s).

typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))

extern "C" void* lbl_1_bss_27C0;
extern "C" void* lbl_1_bss_1ED2C;
extern "C" void* lbl_1_bss_84C0;
extern "C" f32 lbl_1_rodata_14CE0;
extern "C" f32 lbl_1_rodata_14CF0;
extern "C" f32 lbl_1_rodata_14CF4;

extern "C" s32 fn_1_197F88(void*, void*, void*, void*);
extern "C" s32 fn_1_197A2C(void*, s32, void*);
extern "C" s32 fn_1_197758(void*, void*);
extern "C" s32 fn_1_1979B0(void*, s32, void*);
extern "C" f32 fn_1_1978E4(void*, s32, void*);
extern "C" s32 fn_1_197AA4(void*, s32, void*);
extern "C" void fn_1_80334(void*, void*, void*, void*, void*);
extern "C" s32 fn_1_9FAF8(void*, void*, s32);
extern "C" void fn_1_91FA8(void*, s32);
extern "C" void fn_1_9F92C(void*, void*);

static s32 frame_delta() {
    void* p = lbl_1_bss_84C0;
    p = *(void**)((u8*)p + 4);
    return *(s32*)((u8*)p + 8);
}

// segment timer ran out: kick the entry unless the kart is already in the
// finish state
static void timer_tick(void* self, void* obj) {
    void* kart = PTR(obj, 4);
    if (S32(PTR(kart, 0x78), 0x3E0) == 4) {
        return;
    }
    F32(obj, 0x44) = lbl_1_rodata_14CE0;
    if (fn_1_9FAF8(self, obj, 1)) {
        fn_1_91FA8(PTR(kart, 0x78), 1);
    }
}

extern "C" void fn_1_9F420(void* self, void* obj) {
    if (PTR(self, 4) == 0) {
        return;
    }
    if (S32(obj, 0x20) < 0) {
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
        for (s32 i = 0; i < 8; i++) {
            S32(obj, 0x50 + i * 4) = 0;
        }
        if (PTR(self, 4) != 0) {
            s32 a;
            s32 b;
            if (fn_1_197F88(PTR(self, 4), (u8*)obj + 8, &a, &b)) {
                S32(obj, 0x1C) = a;
                S32(obj, 0x20) = b;
            }
        }
    }
    if (S32(PTR(PTR(obj, 4), 0x78), 0x3E0) == 9) {
        return;
    }
    void* entry = *(void**)((u8*)PTR(PTR(self, 4), 0x10) + S32(obj, 0x1C) * 4);
    if (!fn_1_197A2C(entry, S32(obj, 0x20), (u8*)obj + 8)) {
        if (S32(obj, 0x20) != 0) {
            S32(obj, 0x20) -= 1;
        } else if (S32(obj, 0x1C) != 0) {
            S32(obj, 0x1C) = 0;
            entry = *(void**)PTR(PTR(self, 4), 0x10);
            S32(obj, 0x20) = fn_1_197758(entry, (u8*)obj + 8);
        } else {
            S32(obj, 0x24) -= 1;
            S32(obj, 0x20) = S32(PTR(entry, 0x10), 0x8) - 2;
        }
    }
    if (!fn_1_1979B0(entry, S32(obj, 0x20), (u8*)obj + 8)) {
        if (S32(obj, 0x20) == S32(PTR(entry, 0x10), 0x8) - 2) {
            if (S32(obj, 0x1C) == 0) {
                S32(obj, 0x24) += 1;
                if (S32(obj, 0x24) > S32(obj, 0x2C)) {
                    S32(obj, 0x2C) = S32(obj, 0x24);
                    F32(obj, 0x30) = lbl_1_rodata_14CE0;
                    F32(obj, 0x34) = lbl_1_rodata_14CE0;
                    void* mgr = lbl_1_bss_27C0;
                    if (S32(mgr, 0x58) != 0xB && S32(mgr, 0x124) != 7 &&
                        U8(obj, 0x15) == 0 && S32(mgr, 0x4C) != 0 &&
                        S32(obj, 0x24) > S32(mgr, 0x4C)) {
                        U8(obj, 0x15) = 1;
                        fn_1_80334(lbl_1_bss_1ED2C, PTR(mgr, 0x50),
                                   PTR(mgr, 0x54), PTR(mgr, 0x58),
                                   PTR(obj, 4));
                    }
                    U8(obj, 0x48) = 1;
                }
                S32(obj, 0x20) = 0;
            } else {
                S32(obj, 0x1C) = 0;
                entry = *(void**)PTR(PTR(self, 4), 0x10);
                S32(obj, 0x20) = fn_1_197758(entry, (u8*)obj + 8);
            }
        } else {
            S32(obj, 0x20) += 1;
        }
    }
    f32 v = fn_1_1978E4(entry, S32(obj, 0x20), (u8*)obj + 8);
    if (v < lbl_1_rodata_14CE0) {
        F32(obj, 0x44) += lbl_1_rodata_14CF0 * (f32)frame_delta();
        if (F32(obj, 0x44) > lbl_1_rodata_14CF4) {
            timer_tick(self, obj);
        }
        return;
    }
    if (fn_1_197AA4(entry, S32(obj, 0x20), (u8*)obj + 8)) {
        F32(obj, 0x44) = lbl_1_rodata_14CE0;
    } else {
        F32(obj, 0x44) += lbl_1_rodata_14CF0 * (f32)frame_delta();
        if (F32(obj, 0x44) > lbl_1_rodata_14CF4) {
            timer_tick(self, obj);
            return;
        }
    }
    F32(obj, 0x28) = v;
    F32(obj, 0x38) = F32(self, 0x2C) * (f32)S32(obj, 0x24) + F32(obj, 0x28);
    F32(obj, 0x30) = F32(obj, 0x28) / F32(self, 0x2C);
    if (S32(obj, 0x24) == S32(obj, 0x2C)) {
        if (!(F32(obj, 0x3C) > F32(obj, 0x38))) {
            F32(obj, 0x3C) = F32(obj, 0x38);
        }
        if (!(F32(obj, 0x34) > F32(obj, 0x30))) {
            F32(obj, 0x34) = F32(obj, 0x30);
        }
    }
    fn_1_9F92C(self, obj);
}
