// REL unit .text 0x1F40AC..0x1F4128: forward to fn_80094348 with the
// +0xC word of arg1, and the two conditional fn_8005A814 calls
// (gated on the +0x54/+0x58 words) followed by fn_80058A3C. Verified
// against the retail disassembly.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments verified against the retail disassembly; GC/2.7
// register allocation/scheduling differs (see the fuzzy rows).

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct Obj40 {
    u8 pad00[0xC];
    void* fC;         // +0x0C
};

struct Self40 {
    u8 pad00[0x54];
    u32 f54;          // +0x54
    u32 f58;          // +0x58
};

extern "C" {
void fn_80094348(void* self, void* obj, void* a2, s32 a3);
void fn_8005A814(void* self);
void fn_80058A3C(void* self);
}

extern "C" void fn_1_1F40AC(void* arg0, Obj40* arg1) {
    fn_80094348(arg0, arg1, arg1->fC, 0);
}

extern "C" void fn_1_1F40D4(Self40* arg0) {
    if (arg0->f54 != 0)
        fn_8005A814(arg0);
    if (arg0->f58 != 0)
        fn_8005A814(arg0);
    fn_80058A3C(arg0);
}
