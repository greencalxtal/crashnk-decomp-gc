// REL unit .text 0x1EF49C..0x1EF54C: forward the three words at
// +8/+0xC/+0x10 to fn_801666DC (fn_1_1EF49C) and to fn_80166744
// (fn_1_1EF4F4), each with arg1 first. Verified against the retail
// disassembly.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;

struct Self {
    u8 pad00[8];
    void* f8;         // +0x08
    void* fC;         // +0x0C
    void* f10;        // +0x10
};

extern "C" {
void fn_801666DC(s32 a, void* b);
void fn_80166744(s32 a, void* b);
}

extern "C" void fn_1_1EF49C(Self* arg0, s32 arg1) {
    fn_801666DC(arg1, arg0->f8);
    fn_801666DC(arg1, arg0->fC);
    fn_801666DC(arg1, arg0->f10);
}

extern "C" void fn_1_1EF4F4(Self* arg0, s32 arg1) {
    fn_80166744(arg1, arg0->f8);
    fn_80166744(arg1, arg0->fC);
    fn_80166744(arg1, arg0->f10);
}
