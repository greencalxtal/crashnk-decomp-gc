// REL unit .text 0x280CE4..0x280EF8: segment test
// against arg0 through slots 0x1C/0x20. When
// fabs(*(arg1+0x44)) > lbl_1_rodata_1ABC8 (0.99),
// project through slot 0x20 into locals and check
// the signed distance against 0 and *(arg1+0x30),
// storing it and the projection to arg2 on success.
// Otherwise interpolate between the two slot-0x1C
// parameters at (arg1+0x10,+0x18) and (+0x20,+0x28)
// (rejecting equal less-than signs against
// +0x14/+0x24), project the interpolated point
// through slot 0x20, and store the results.

typedef signed int s32;
typedef float f32;

extern float lbl_1_rodata_1ABC8;
extern float lbl_1_rodata_1ABCC;

static inline f32 fabsf(f32 x) { return __fabsf(x); }

typedef f32 (*Slot1CFn)(void* self, f32 a, f32 b);
typedef void (*Slot20Fn)(void* self, void* outA, void* outB,
                         f32 x, f32 y);

extern "C" s32 fn_1_280CE4(void* arg0, void* arg1_, void* arg2_) {
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    if (fabsf(*(f32*)(arg1 + 0x44)) > lbl_1_rodata_1ABC8) {
        f32 local14[4];
        f32 local30[4];
        f32 var;
        ((Slot20Fn*)(*(char**)arg0))[8](
            arg0, local14, local30, *(f32*)(arg1 + 0x10),
            *(f32*)(arg1 + 0x18));
        if (*(f32*)(arg1 + 0x44) > lbl_1_rodata_1ABCC) {
            var = local14[0] - *(f32*)(arg1 + 0x14);
        } else {
            var = *(f32*)(arg1 + 0x14) - local14[0];
        }
        if (var < lbl_1_rodata_1ABCC) {
            return 0;
        }
        if (var > *(f32*)(arg1 + 0x30)) {
            return 0;
        }
        *(f32*)(arg2 + 8) = var;
        *(f32*)(arg2 + 0x10) = local30[0];
        *(f32*)(arg2 + 0x14) = local30[1];
        *(f32*)(arg2 + 0x18) = local30[2];
        *(f32*)(arg2 + 0x1C) = local30[3];
        return 1;
    }
    {
        f32 t1 = ((Slot1CFn*)(*(char**)arg0))[7](
            arg0, *(f32*)(arg1 + 0x10), *(f32*)(arg1 + 0x18));
        f32 t2 = ((Slot1CFn*)(*(char**)arg0))[7](
            arg0, *(f32*)(arg1 + 0x20), *(f32*)(arg1 + 0x28));
        f32 a14 = *(f32*)(arg1 + 0x14);
        f32 a24 = *(f32*)(arg1 + 0x24);
        f32 t;
        f32 scaled;
        f32 local10[4];
        f32 local20[4];
        if ((t1 < a14) == (t2 < a24)) {
            return 0;
        }
        t = (a14 - t1) / ((t2 - t1) - (a24 - a14));
        scaled = t * *(f32*)(arg1 + 0x30);
        ((Slot20Fn*)(*(char**)arg0))[8](
            arg0, local10, local20,
            *(f32*)(arg1 + 0x10) + scaled * *(f32*)(arg1 + 0x40),
            *(f32*)(arg1 + 0x18) + scaled * *(f32*)(arg1 + 0x48));
        *(f32*)(arg2 + 0x10) = local20[0];
        *(f32*)(arg2 + 0x14) = local20[1];
        *(f32*)(arg2 + 0x18) = local20[2];
        *(f32*)(arg2 + 0x1C) = local20[3];
        *(f32*)(arg2 + 8) = scaled;
        return 1;
    }
}
