// Engine unit .text 0x800F41E8..0x800F4324: cached fixed-point scaling
// helper (1 function, retail fn_800F41E8).
//
// Arguments from the retail registers: r3 is the target object, r4 is
// never read (one caller passes whatever its own r4 holds, another passes
// the low word left by __cvt_dbl_usll, so the second parameter is unused),
// and the 64-bit value arrives in the r5:r6 pair (high word in r5).
// The result is cached in the trailing fields of the large bss object at
// lbl_8023E788: the last input value (0x380) with its init flag (0x388),
// the last scaled result (0x390) with its flag (0x398) and the last scale
// float (0x39C) with its flag (0x3A0). The cache is rebuilt only when the
// input or the object's scale float at +0x38 differs: the input shifted
// right 18, converted to float, multiplied by the scale and converted
// back to unsigned long long. The cached result shifted left 18 is then
// added to the object's 64-bit accumulator at +0x40 and stored at +0x28.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_types.h"

#pragma auto_inline off

struct Fn800F41E8Cache {
    igU8 pad380[0x380];
    igU64 input;      // 0x380
    igS8 inputInit;   // 0x388
    igU8 pad390[7];
    igU64 result;     // 0x390
    igS8 resultInit;  // 0x398
    igU8 pad39C[3];
    igF32 scale;      // 0x39C
    igS8 scaleInit;   // 0x3A0
};

struct Fn800F41E8Obj {
    igU8 pad28[0x28];
    igU64 out;        // 0x28
    igU8 pad38[8];
    igF32 scale;      // 0x38
    igU8 pad40[4];
    igU64 acc;        // 0x40
};

extern "C" Fn800F41E8Cache lbl_8023E788;

extern "C" void fn_800F41E8(Fn800F41E8Obj* obj, int unused, igU64 value) {
    Fn800F41E8Cache* cache = &lbl_8023E788;
    if (cache->inputInit == 0) {
        cache->input = -1;
        cache->inputInit = 1;
    }
    if (cache->resultInit == 0) {
        cache->result = 0;
        cache->resultInit = 1;
    }
    if (cache->scaleInit == 0) {
        cache->scale = -1.0f;
        cache->scaleInit = 1;
    }
    if (cache->input != value || cache->scale != obj->scale) {
        cache->result = (igU64)((igF32)(igU32)(value >> 18) * obj->scale);
        cache->input = value;
        cache->scale = obj->scale;
    }
    obj->out = (cache->result << 18) + obj->acc;
}
