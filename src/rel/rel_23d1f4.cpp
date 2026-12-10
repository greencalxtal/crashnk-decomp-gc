// REL unit .text 0x23D1F4..0x23D21C (carved from auto/tu_23d064).
//
// fn_1_23D1F4 formats the argument into the 0x20-byte buffer at +0x98 of the
// object with fn_1_13A368. Its only caller, fn_1_23D1B8, ignores the result.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_13A368(char*, const char*, int);

void fn_1_23D1F4(void* self, const char* src) {
    fn_1_13A368((char*)self + 0x98, src, 0x20);
}
} // extern "C"
