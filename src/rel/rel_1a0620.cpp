// REL unit .text 0x1A0620..0x1A0660 (VV: stub and memory compare).
//
// The rest of the original TU stays in auto/tu_1a0660.cpp. Names are local
// placeholders: only the call target and offsets are verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;
typedef signed long s32;

extern "C" {
int memcmp(const void* a, const void* b, u32 n);

s32 fn_1_1A0620(void) {
    return 0;
}

bool fn_1_1A0628(void* unused, void* a, void* b) {
    return memcmp(a, b, 0x14) == 0;
}
}
