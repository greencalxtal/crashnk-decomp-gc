// REL unit .text 0x396A8..0x396DC: calls fn_1_39638 on the object, then
// clears the word at offset 0x14 (the fn_1_1A0134 shape with another callee
// and offset).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef int s32;

extern "C" {
void fn_1_39638(void* object);

void fn_1_396A8(s32* arg0) {
    fn_1_39638(arg0);
    arg0[5] = 0;
}
}
