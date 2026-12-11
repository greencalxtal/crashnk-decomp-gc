// REL unit .text 0x5739C..0x573D4 (inside auto/tu_0530b8): add a delta to the
// counter at +0xB0, clamp it to the manager limit at +0x64, and publish it to
// the object at +0x78, field +0x430.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" char* lbl_1_bss_27C0;

extern "C" void fn_1_5739C(char* self, int delta) {
    int value = *(int*)(self + 0xB0) + delta;
    int limit = *(int*)(lbl_1_bss_27C0 + 0x64);
    if (limit < value) {
        value = limit;
    }
    *(int*)(self + 0xB0) = value;
    *(int*)(*(char**)(self + 0x78) + 0x430) = *(int*)(self + 0xB0);
}
