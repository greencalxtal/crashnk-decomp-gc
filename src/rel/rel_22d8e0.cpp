// REL unit .text 0x22D8E0..0x22DCE0 (VV effects, 2 functions).
//
//   fn_1_22D8E0 (920 B): picks an object through the manager tables, takes the
//     lengths of its three vectors (+0x2C, +0x0C, +0x1C), and for the average
//     length / scale ratio runs the list of arg (+0x1C) with two virtuals per
//     item (vtbl +0x90 with v/scale, and +0x74 with the scaled +0x0C vector
//     when arg +0x24 is set). Then arg +0x20 = average and fn_800FF880.
//   fn_1_22DC78 (104 B): fn_1_22B270 when the manager is missing or not ready,
//     then fn_801361E0(global, manager, fn_1_22D8E0).
//
// Offsets and calls come from the retail disassembly. The loop test compiles to
// "scale >= A || scale <= B" (A < B), so it is false only for NaN; kept as is.
// Flags: cflags_rel (GC/2.7), see configure.py.

#include "fake_tgmath.h"

typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

typedef void (*VecFn)(void* self, float* v);

extern "C" {
extern void* lbl_80239590;    // manager (index at +8)
extern void* lbl_80239508;    // class descriptor (offset at +8)
extern void* lbl_802394F4;    // class descriptor (offset at +8)
extern void* lbl_80239490;    // class meta for fn_8005A5AC (unused here)
extern void* lbl_1_bss_6092C;
extern void* lbl_8023F720;
extern void* lbl_802329D0;
void fn_800FF880(void* self, void* arg);
void fn_1_22B270();
void fn_801361E0(void* a, void* b, void (*fn)(void*, void*));
}

static inline void* rdPtr(const void* p, u32 off) {
    return *(void* const*)((const u8*)p + off);
}

static inline s32 rdInt(const void* p, u32 off) {
    return *(const s32*)((const u8*)p + off);
}

// Vector length, with the same operation order as the retail code; <= 0 is returned as is.
static float vlen(const float* v) {
    float s = v[1] * v[1];
    s = v[0] * v[0] + s;
    s = v[2] * v[2] + s;
    return s > 0.0f ? sqrtf(s) : s;
}

extern "C" void fn_1_22D8E0(void* self, void* arg) {
    u8* s = (u8*)self;
    u8* a = (u8*)arg;
    u8* m1 = (u8*)lbl_80239590;
    u8* x = (u8*)rdPtr(s, 0x34);
    u8* y = (u8*)rdPtr(x, 0x10);
    s32 idx = rdInt(m1, 0x8);
    s32* table = (s32*)rdPtr(x, 0x44);
    void** z = (void**)rdPtr(y, 0x10);
    u8* q = (u8*)z[table[idx]];

    // selected object: items[k], or the last item / fallback when k < 0
    s32 k = rdInt(q, 0x18);
    u8* sel;
    if (k < 0) {
        s32 n = rdInt(q, 0x8);
        if (n == 0) {
            sel = (u8*)rdPtr(q, 0x14);
        } else {
            sel = (u8*)((void**)rdPtr(q, 0x10))[n - 1];
        }
    } else {
        sel = (u8*)((void**)rdPtr(q, 0x10))[k];
    }

    float lenA = vlen((const float*)(sel + 0x2C));
    float lenB = vlen((const float*)(sel + 0x0C));
    float lenC = vlen((const float*)(sel + 0x1C));
    float avg = (lenA + (lenB + lenC)) / 3.0f;
    float scale = avg / *(float*)(a + 0x20);

    // shortcut: the retail test runs the loop for every non-NaN scale
    if (scale >= 0.9999995f || scale <= 1.0000005f) {
        for (s32 i = 0; i < rdInt(rdPtr(a, 0x1C), 0x8); i++) {
            u8* obj = (u8*)((void**)rdPtr(rdPtr(a, 0x1C), 0x10))[i];
            void** vt = *(void***)obj;

            float* v = (float*)(obj + rdInt(lbl_80239508, 0x8));
            float buf[3];
            buf[0] = v[0] / scale;
            buf[1] = v[1] / scale;
            buf[2] = v[2] / scale;
            ((VecFn)vt[0x90 / 4])(obj, buf);

            if (a[0x24] != 0) {
                float* v3 = (float*)(obj + rdInt(lbl_802394F4, 0x8));
                float buf2[4];
                buf2[0] = v3[0] * scale;
                buf2[1] = v3[1] * scale;
                buf2[2] = v3[2] * scale;
                buf2[3] = v3[3];
                ((VecFn)vt[0x74 / 4])(obj, buf2);
            }
        }
        *(float*)(a + 0x20) = avg;
    }
    fn_800FF880(self, arg);
}

extern "C" void fn_1_22DC78() {
    void* g = lbl_8023F720;
    void* m = lbl_1_bss_6092C;
    if (m == 0 || (rdInt(m, 0x24) & 4) == 0) {
        fn_1_22B270();
    }
    fn_801361E0(g, lbl_1_bss_6092C, fn_1_22D8E0);
}
