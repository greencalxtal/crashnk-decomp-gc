// REL unit .text 0x25274C..0x252764 (from tu_25274c).
//
// fn_1_25274C(arg0, arg1): return *(arg0+4) != *(arg1+4) as 0/1
// (subf/or/srwi 31 of the difference; m2c inverted it to ==).
// Used by the vendor units as the by-id lookup predicate.
//
// EQUIVALENT (docs/EQUIVALENT.md): scheduling differs.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed int s32;

extern "C" s32 fn_1_25274C(void* arg0, void* arg1);

extern "C" s32 fn_1_25274C(void* arg0, void* arg1) {
    return *(s32*)((char*)arg0 + 4) != *(s32*)((char*)arg1 + 4);
}
