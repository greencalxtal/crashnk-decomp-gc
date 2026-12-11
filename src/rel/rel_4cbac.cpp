// REL unit .text 0x4CBAC..0x4CBCC (inside auto/tu_04c6ec): how long the
// request has been waiting, in loader ticks.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" extern void* lbl_1_bss_84C0;

extern "C" int fn_1_4CBAC(char* arg0) {
    return *(int*)(*(char**)((char*)lbl_1_bss_84C0 + 8) + 0xC) - *(int*)(arg0 + 8);
}
