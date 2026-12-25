// REL unit .text 0x4CB88..0x4CBAC (inside auto/tu_04c6ec): record the loader
// timestamp into the request and mark it ready.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" extern void* lbl_1_bss_84C0;

extern "C" void fn_1_4CB88(char* arg0) {
    *(int*)(arg0 + 8) = *(int*)(*(char**)((char*)lbl_1_bss_84C0 + 8) + 0xC);
    *(unsigned char*)(arg0 + 4) = 1;
}
