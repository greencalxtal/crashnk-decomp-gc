// REL unit .text 0x1D4A40..0x1D4A60 (from tu_1d4a40).
//
// fn_1_1D4A40(self): return *(self+0x4)+0x68 (word).
// fn_1_1D4A4C(self, index): return *(self+0x4)[index]+0x48 (word).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed int s32;

struct Elem68 {
    char pad0[0x68];
    s32 f68;  // 0x68
};

struct Elem48 {
    char pad0[0x48];
    s32 f48;  // 0x48
};

struct Self {
    char pad0[4];
    char* f4;  // 0x4
};

extern "C" s32 fn_1_1D4A40(Self* self) {
    return ((Elem68*)self->f4)->f68;
}

extern "C" s32 fn_1_1D4A4C(Self* self, s32 index) {
    Elem48* elem = (Elem48*)(self->f4 + index * 4);
    return elem->f48;
}
