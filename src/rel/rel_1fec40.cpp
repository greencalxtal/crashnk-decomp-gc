// REL unit .text 0x1FEC40..0x1FEC74: calls the DOL helper fn_80058A2C on the
// object, then clears the word at offset 8 (the fn_1_1A0134 shape with
// another callee and offset).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef int s32;

extern "C" {
void fn_80058A2C(void* object);

void fn_1_1FEC40(s32* arg0) {
    fn_80058A2C(arg0);
    arg0[2] = 0;
}
}
