// REL unit .text 0x7F828..0x7F84C (from tu_07edf0).
//
// Forwards the pointer at +0x14 of the object to fn_1_868E0. The same shape
// as the DOL twin fwd_800095f0, which forwards +0x8.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
unsigned char fn_1_868E0(void* arg);

unsigned char fn_1_7F828(void* self) {
    return fn_1_868E0(*(void**)((char*)self + 0x14));
}
}
