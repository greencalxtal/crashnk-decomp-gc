// REL unit .text 0x14CEA4..0x14CECC: calls fn_1_13A368 with the object plus
// 0xAC, the source string and 0x20 (the fn_1_23D1F4 shape with another
// offset).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_13A368(char*, const char*, int);

void fn_1_14CEA4(void* self, const char* src) {
    fn_1_13A368((char*)self + 0xAC, src, 0x20);
}
} // extern "C"
