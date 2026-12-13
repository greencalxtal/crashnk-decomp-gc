// REL unit .text 0x1D4AA8..0x1D4ABC (from tu_1d4aa8).
//
// fn_1_1D4AA8(self, index): return *(self+0x4)[index]+0x6C (word).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;
typedef signed int s32;

struct Elem {
    char pad0[0x6C];
    s32 f6C;  // 0x6C
};

struct Self {
    char pad0[4];
    char* f4;  // 0x4
};

extern "C" s32 fn_1_1D4AA8(Self* self, s32 index) {
    Elem* elem = (Elem*)(self->f4 + index * 4);
    return elem->f6C;
}
