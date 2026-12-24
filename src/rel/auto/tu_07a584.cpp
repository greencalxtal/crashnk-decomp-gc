// main_rel unit .text 0x7A584-0x7A7D0
// fn_1_7A584: advances self+0x14 by self+0x1c, then walks the list arg. For
// each entry with a non-null sub-object at +0x158 it clamps a curve value,
// compares squared distance against two tables of self and stores a limit at
// entry+0x21c and entry+0x1f4.
#include "dolphin/types.h"

extern "C" f32 lbl_1_rodata_149A4;
extern "C" f32 lbl_1_rodata_149A8;
extern "C" f32 lbl_1_rodata_149AC;
extern "C" f32 lbl_1_rodata_149B0;
extern "C" f32 lbl_1_rodata_149B4;

extern "C" void fn_1_77854(void* out, void* list);
extern "C" void fn_1_77848(void* out, void* list);
extern "C" f32 fn_1_5754C(void* p);
extern "C" s32 fn_1_57474(void* o);

extern "C" void fn_1_7A584(void* self_, void* arg) {
    char* self = (char*)self_;
    *(s32*)(self + 0x14) = *(s32*)(self + 0x14) + *(s32*)(self + 0x1c);
    void* it = 0;
    fn_1_77854(&it, arg);
    for (;;) {
        void* end = 0;
        fn_1_77848(&end, arg);
        if (it == end) {
            break;
        }
        char* e = *(char**)((char*)it + 8);
        char* m = *(char**)(e + 0x158);
        if (m != 0) {
            // First clamp: the curve value, bounded below by 149A4.
            f32 f1 = fn_1_5754C(e);
            if (f1 >= lbl_1_rodata_149A4) {
                f1 = lbl_1_rodata_149A4;
            } else {
                f1 = fn_1_5754C(e);
            }
            // Second clamp: raised to at least 149A8, capped at 149A4.
            if (f1 > lbl_1_rodata_149A8) {
                f32 cc = fn_1_5754C(e);
                if (cc >= lbl_1_rodata_149A4) {
                    f1 = lbl_1_rodata_149A4;
                } else {
                    f1 = fn_1_5754C(e);
                }
            } else {
                f1 = lbl_1_rodata_149A8;
            }
            f32 dy = *(f32*)(e + 0x14) - *(f32*)(m + 0x14);
            f32 dx = *(f32*)(e + 0x10) - *(f32*)(m + 0x10);
            f32 dz = *(f32*)(e + 0x18) - *(f32*)(m + 0x18);
            f32 dist = dz * dz + (dx * dx + dy * dy);
            s32 r30 = (s32)(lbl_1_rodata_149AC * f1);
            s32 r27 = fn_1_57474(m);
            s32 r3 = fn_1_57474(e);
            if (r3 < r27) {
                if (dist > *(f32*)(self + 0x20 + 4 * r30)) {
                    *(f32*)(e + 0x21c) = lbl_1_rodata_149B0;
                }
            } else {
                if (dist > *(f32*)(self + 0x48 + 4 * r30)) {
                    *(f32*)(e + 0x21c) = lbl_1_rodata_149B4;
                }
            }
            // Limit from the sub-object at m+0x78 (three pointer hops).
            char* x = *(char**)(m + 0x78);
            char* y = *(char**)(x + 0x2c);
            char* z = *(char**)y;
            f32 base = *(f32*)(z + 0x60);
            f32 scaled = *(f32*)(self + 0x70 + 4 * r30) * *(f32*)(e + 0x21c);
            f32 f3 = base + scaled;
            f32 f2 = *(f32*)(self + 0xc0 + 4 * r30);
            f32 lo = (f3 < f2) ? f3 : f2;
            f32 hi = *(f32*)(self + 0x98 + 4 * r30);
            if (lo > hi) {
                if (f3 < f2) {
                    f2 = f3;
                }
            } else {
                f2 = hi;
            }
            *(f32*)(e + 0x1f4) = f2;
        }
        it = *(void**)it;
    }
}
