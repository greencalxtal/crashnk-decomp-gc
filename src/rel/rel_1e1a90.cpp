// REL unit .text 0x1E1A90..0x1E1BF4 (fn_1_1E1A90): curve evaluation
// (called from rel_1e0b24 with the +0x38 curve and a normalized stamp).
// Wraps or clamps the input t into [min,max] (+0x18/+0x1C) according to
// the mode word at +8, finds the key segment in the array reached
// through +0x10/+0x10, and lerps the value array reached through
// +0x14/+0x10. Verified against the retail disassembly (the m2c draft
// cannot decode the cror eq,lt,eq <= tests). Type and member names are
// placeholders.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same instructions and
// layout; GC/2.7 colours the float locals f4/f0/f5 where retail uses
// f5/f3/f4 (register allocation only).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct ArrHolder {
    u8 pad00[0x10];
    f32* arr; // +0x10
};

struct Curve {
    u8 pad00[8];
    s32 mode;         // +0x08
    s32 count;        // +0x0C
    ArrHolder* keys;  // +0x10
    ArrHolder* values;// +0x14
    f32 min;          // +0x18
    f32 max;          // +0x1C
};

extern "C" f32 fn_1_1E1A90(Curve* curve, f32 t) {
    f32 range;
    f32 numerator;
    f32 temp;
    f32 var = curve->min;
    f32* values = curve->values->arr;
    f32* keys = curve->keys->arr;
    if (!(var <= t && t <= curve->max)) {
        if (curve->mode == 0) {
            range = curve->max - var;
            numerator = t - var;
            temp = numerator / range;
            if (temp < 0.0f) {
                temp = temp - (f32)(s32)(temp - 1.0f);
            } else {
                temp = temp - (f32)(s32)temp;
            }
            var = var + temp * range;
        } else {
            var = t < var ? var : curve->max;
        }
    } else {
        var = t;
    }
    s32 i = 1;
    s32 n = curve->count;
    while (i < n) {
        if (var <= keys[i])
            break;
        i = i + 1;
    }
    f32 t0 = keys[i - 1];
    f32 v0 = values[i - 1];
    return ((var - t0) / (keys[i] - t0)) * (values[i] - v0) + v0;
}
