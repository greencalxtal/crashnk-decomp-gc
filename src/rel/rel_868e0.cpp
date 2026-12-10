// REL unit .text 0x868E0..0x868E8 (from tu_0868e0).
//
// A one-byte field getter (+0x18).
//
// Names are local placeholders: only offsets are verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

extern "C" {
u8 fn_1_868E0(void* self) {
    return *(u8*)((char*)self + 0x18);
}
} // extern "C"
