// REL unit .text 0x1D489C..0x1D48D0 (from tu_1d489c).
//
// fn_1_1D489C(self, a4..a10, stack1, stack2): fn_1_12F84C(*(self+0x4),
//   a4..a10, stack1, stack2). Retail copies the two incoming stack
//   arguments (SP+8/SP+12) to the outgoing stack area and passes
//   r4..r10 through unchanged; declaring both callees with ten
//   parameters reproduces that. (Types of a4..a10/stack args are not
//   read here; all are word-sized registers/stack slots.)
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed int s32;

struct Self {
    char pad0[4];
    void* f4;  // 0x4
};

extern "C" {
void fn_1_12F84C(void* a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6,
                 s32 a7, s32 stack1, s32 stack2);
}

extern "C" void fn_1_1D489C(Self* self, s32 a4, s32 a5, s32 a6, s32 a7,
                            s32 a8, s32 a9, s32 a10, s32 stack1, s32 stack2) {
    fn_1_12F84C(self->f4, a4, a5, a6, a7, a8, a9, a10, stack1, stack2);
}
