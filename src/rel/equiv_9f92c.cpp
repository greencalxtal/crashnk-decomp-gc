// REL unit .text 0x9F92C..0x9FDD0 (Kart physics): the split-entry direction
// classifier (fn_1_9F92C), the segment-timer advance that re-targets the
// split entry through fn_1_197F88/fn_1_1978E4 and fires fn_1_80334 (fn_1_9FAF8),
// and the split-rank sort (fn_1_9FC88).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md):
// - fn_1_9F92C: same loads, same float tests and the same min/max clamp of the
//   obj+0x40 value; mwcc fuses the dot product and orders the compare/branch
//   pairs differently. The retail stack copies of the position vector (and the
//   1.0f slots) are dead stores that are not kept.
// - fn_1_9FAF8: same calls and field offsets; the threshold 0.8 * self+0x2C is
//   computed once, the branch shape differs.
// - fn_1_9FC88: same two-phase exchange sort (ascending by +0x18, then the
//   rank pass over +0x15/+0x14/+0x38); the loop shape and register colouring
//   differ.
//
// Every field offset and call argument below was read from the retail
// disassembly (build/GCNE7D/main_rel/asm/auto/tu_09f92c.s).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))

extern "C" void* lbl_1_bss_27C0;
extern "C" void* lbl_1_bss_1ED2C;
extern "C" f32 lbl_1_rodata_14CE0;  // 0.0
extern "C" f32 lbl_1_rodata_14CE4;  // 0.8
extern "C" f32 lbl_1_rodata_14CF8;  // 6.0
extern "C" f32 lbl_1_rodata_14CFC;  // 2.0
extern "C" f32 lbl_1_rodata_14D00;  // 7.5

extern "C" u8 fn_1_197F88(void*, void*, void*, void*);
extern "C" f32 fn_1_1978E4(void*, s32, void*);
extern "C" void fn_1_80334(void*, void*, void*, void*, void*);

// Classifies the kart against the split entry's direction vector. The
// vector is the second of the two (+0x2C) pointers of the kart's state block
// (+0x78): offsets +0x50..+0x58 while the state's +0x42C speed is above 6.0
// and +0x429 is clear, +0x10..+0x18 otherwise. The dot product of the
// entry's position (indexed by obj+0x1C, obj+0x20) with that vector decides
// whether obj+0x49 flips and the obj+0x40 clamp runs.
extern "C" void fn_1_9F92C(void* self, void* obj) {
    void* kart = PTR(obj, 4);
    void* st = PTR(kart, 0x78);
    if (S32(st, 0x3E0) == 7) {
        return;
    }

    void* q = PTR(PTR(st, 0x2C), 0);
    f32 vx;
    f32 vy;
    f32 vz;
    if (F32(st, 0x42C) > lbl_1_rodata_14CF8 && U8(st, 0x429) == 0) {
        vx = F32(q, 0x50);
        vy = F32(q, 0x54);
        vz = F32(q, 0x58);
    } else {
        vx = F32(q, 0x10);
        vy = F32(q, 0x14);
        vz = F32(q, 0x18);
    }

    void* mgr = PTR(self, 4);
    void* entry = *(void**)((u8*)PTR(mgr, 0x10) + S32(obj, 0x1C) * 4);
    u8* pos = (u8*)PTR(PTR(entry, 0x10), 0x10) + S32(obj, 0x20) * 0x30 + 0x14;
    f32 px = F32(pos, 0);
    f32 py = F32(pos, 4);
    f32 pz = F32(pos, 8);
    f32 dot = px * vx + py * vy + pz * vz;

    if (U8(obj, 0x49) != 0) {
        if (dot >= lbl_1_rodata_14CE0) {
            F32(obj, 0x40) = F32(obj, 0x38);
        } else {
            f32 m = F32(obj, 0x40);
            if (!(m < F32(obj, 0x38))) {
                m = F32(obj, 0x38);
            }
            F32(obj, 0x40) = m;
            if (F32(obj, 0x38) - F32(obj, 0x40) > lbl_1_rodata_14CFC) {
                U8(obj, 0x49) = 0;
            }
        }
    } else {
        if (dot <= lbl_1_rodata_14CE0) {
            F32(obj, 0x40) = F32(obj, 0x38);
        } else {
            f32 m = F32(obj, 0x40);
            if (!(m > F32(obj, 0x38))) {
                m = F32(obj, 0x38);
            }
            F32(obj, 0x40) = m;
            if (F32(obj, 0x40) - F32(obj, 0x38) > lbl_1_rodata_14D00) {
                U8(obj, 0x49) = 1;
            }
        }
    }
}

// Segment timer step: looks the obj's split index up in the track (fn_1_197F88
// yields the entry index and the sub-index), samples the entry's segment
// function at the obj's position, and advances the obj+0x24 lap counter when
// the sample crosses the 0.8 * self+0x2C band. A new best lap fires fn_1_80334
// for the manager's track data. Always stores the new indices and returns 0.
extern "C" s32 fn_1_9FAF8(void* self, void* obj) {
    if (PTR(self, 4) == 0) {
        return 0;
    }
    s32 idx;
    s32 sub;
    if (!fn_1_197F88(PTR(self, 4), (u8*)obj + 8, &idx, &sub)) {
        return 0;
    }
    void* entry = *(void**)((u8*)PTR(PTR(self, 4), 0x10) + idx * 4);
    f32 v = fn_1_1978E4(entry, sub, (u8*)obj + 8);
    if (!(v >= lbl_1_rodata_14CE0)) {
        f32 thr = lbl_1_rodata_14CE4 * F32(self, 0x2C);
        f32 d = v - F32(obj, 0x28);
        if (d > thr) {
            S32(obj, 0x24) -= 1;
        } else {
            d = F32(obj, 0x28) - v;
            if (d > thr) {
                S32(obj, 0x24) += 1;
                if (S32(obj, 0x24) > S32(obj, 0x2C)) {
                    S32(obj, 0x2C) = S32(obj, 0x24);
                    F32(obj, 0x30) = lbl_1_rodata_14CE0;
                    F32(obj, 0x34) = lbl_1_rodata_14CE0;
                    void* g = lbl_1_bss_27C0;
                    if (S32(g, 0x58) != 0xB && S32(g, 0x124) != 7 &&
                        U8(obj, 0x15) == 0) {
                        s32 n = S32(g, 0x4C);
                        if (n != 0 && S32(obj, 0x24) > n) {
                            U8(obj, 0x15) = 1;
                            fn_1_80334(lbl_1_bss_1ED2C, PTR(g, 0x50),
                                       PTR(g, 0x54), PTR(g, 0x58),
                                       PTR(obj, 4));
                        }
                    }
                    U8(obj, 0x48) = 1;
                }
            }
        }
    }
    S32(obj, 0x1C) = idx;
    S32(obj, 0x20) = sub;
    return 0;
}

// Ranks the (up to eight) non-null entries of the list at arr+8: first an
// exchange sort ascending by +0x18, then a pass that numbers the entries
// with +0x15 clear in ascending +0x38 order, bumping the rank on +0x14.
extern "C" void fn_1_9FC88(void* arr) {
    void* list[8];
    s32 n = 0;
    for (s32 i = 0; i < 8; i++) {
        void* p = PTR(arr, 8 + i * 4);
        if (p == 0) {
            break;
        }
        list[n] = p;
        n += 1;
    }

    for (s32 i = 0; i < n; i++) {
        for (s32 j = i + 1; j < n; j++) {
            if (S32(list[i], 0x18) > S32(list[j], 0x18)) {
                void* t = list[i];
                list[i] = list[j];
                list[j] = t;
            }
        }
    }

    s32 rank = 1;
    for (s32 i = 0; i < n; i++) {
        if (U8(list[i], 0x15) == 0) {
            for (s32 j = i + 1; j < n; j++) {
                if (U8(list[j], 0x15) == 0 &&
                    F32(list[i], 0x38) < F32(list[j], 0x38)) {
                    void* t = list[i];
                    list[i] = list[j];
                    list[j] = t;
                }
            }
            S32(list[i], 0x18) = rank;
        }
        if (U8(list[i], 0x14) != 0) {
            rank += 1;
        }
    }
}
