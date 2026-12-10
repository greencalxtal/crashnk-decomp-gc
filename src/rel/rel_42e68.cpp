// REL unit .text 0x42E68..0x42EA0: calls fn_1_7D86C on the pointer in
// lbl_1_bss_1E6F0 with the second, fourth and fifth arguments, and returns
// the low byte of the result.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#pragma force_active on

extern "C" char lbl_1_bss_1E6F0;
extern "C" int fn_1_7D86C(void* a, void* b, void* c, void* d);

extern "C" unsigned char fn_1_42E68(void* a, void* b, void* c, void* d, void* e) {
    return (unsigned char)fn_1_7D86C(*(void**)&lbl_1_bss_1E6F0, b, d, e);
}
