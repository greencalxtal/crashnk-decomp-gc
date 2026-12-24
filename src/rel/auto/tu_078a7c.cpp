// main_rel unit .text 0x78A7C-0x78CB8 (fn_1_78A7C, fn_1_78C70)
//
// fn_1_78A7C adds +0x1C to +0x14, collects the list's objects (those without
// the flag at +0x158) into a 9-slot table by their class index, then for each
// consecutive pair of present slots computes the distance (sqrt when above the
// threshold), clamps it through fn_1_78C70 and stores the sum at +0x1F4.
// fn_1_78C70 is the clamp: (a - b) / scale, limited to the range +-max.
//
// Equivalent, not matching: sqrt is the library sqrtf, not the retail
// frsqrte refinement (last-bit differences possible).
#include "fake_tgmath.h"

typedef unsigned int u32;
typedef int s32;
typedef float f32;

#define P(p, o) (*(void**)((char*)(p) + (o)))
#define W(p, o) (*(s32*)((char*)(p) + (o)))
#define U(p, o) (*(u32*)((char*)(p) + (o)))
#define F(p, o) (*(f32*)((char*)(p) + (o)))

extern f32 lbl_1_rodata_14958;

extern "C" s32 fn_1_57474(void* o);
extern "C" void fn_1_77848(void* out, void* list);  // end iterator, hidden return
extern "C" void fn_1_77854(void* out, void* list);  // begin iterator, hidden return

static void* list_begin(void* l) { void* it; fn_1_77854(&it, l); return it; }
static void* list_end(void* l) { void* it; fn_1_77848(&it, l); return it; }

extern "C" f32 fn_1_78C70(void* self, f32 a, f32 b);

extern "C" void fn_1_78A7C(void* self, void* list) {
    W(self, 0x14) = W(self, 0x14) + W(self, 0x1C);
    // shortcut: class index assumed 0..8 (the retail table is 9 words on the stack), upgrade if a class above 8 can reach this loop
    void* arr[9];
    for (int k = 0; k < 9; ++k) arr[k] = 0;
    void* cur = list_begin(list);
    while (cur != list_end(list)) {
        void* obj = P(cur, 8);
        if (U(obj, 0x158) == 0) {
            s32 idx = fn_1_57474(obj);
            arr[idx] = obj;
        }
        cur = P(cur, 0);
    }

    f32 f30 = lbl_1_rodata_14958;
    f32 f31 = 0;
    void* r26 = 0;
    for (int k = 0; k < 9; ++k) {
        void* r28 = arr[k];
        if (r28 == 0) continue;
        if (r26 == 0) {
            f31 = F(r28, 0x1F4);
            r26 = r28;
            continue;
        }
        f32 dx = F(r26, 0x10) - F(r28, 0x10);
        f32 dy = F(r26, 0x14) - F(r28, 0x14);
        f32 dz = F(r26, 0x18) - F(r28, 0x18);
        f30 = f30 + F(self, 0x24);
        f32 d2 = dz * dz + (dx * dx + dy * dy);
        f32 dist = d2;
        if (d2 > lbl_1_rodata_14958) dist = sqrtf(d2);
        f32 v = fn_1_78C70(self, dist, f30);
        F(r28, 0x1F4) = f31 + v;
    }
}

extern "C" f32 fn_1_78C70(void* self, f32 a, f32 b) {
    f32 d = a - b;
    f32 scale = F(self, 0x20);
    f32 mx = F(self, 0x28);
    f32 q = d / scale;
    f32 t = (q >= mx) ? mx : q;
    f32 neg = -mx;
    if (!(t > neg)) return neg;
    if (q >= mx) return mx;
    return q;
}
