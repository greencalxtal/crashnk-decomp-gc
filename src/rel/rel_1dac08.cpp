// REL unit .text 0x1DAC08..0x1DAC38 (VV rendering: one function).
//
// fn_800A66FC is a global side-effect call; the argument is returned
// unchanged (retail keeps it in r31 across the call).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed long s32;

extern "C" {
void fn_800A66FC(void* m);

s32 fn_1_1DAC08(s32 arg0) {
    fn_800A66FC((void*)arg0);
    return arg0;
}
}
