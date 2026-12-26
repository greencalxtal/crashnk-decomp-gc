// REL unit .text 0x181948..0x18197C (fn_1_181948): returns the word at
// +0x20, or fn_800EDCB8()'s result when the byte at +0x40 is set.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;

struct Obj {
    u8 pad00[0x20];
    s32 f20;          // 0x20
    u8 pad24[0x40 - 0x24];
    u8 f40;           // 0x40
};

extern "C" s32 fn_800EDCB8(Obj* self, void** source);

extern "C" s32 fn_1_181948(Obj* obj, void** source) {
    if (obj->f40 != 0) {
        return fn_800EDCB8(obj, source);
    }
    return obj->f20;
}
