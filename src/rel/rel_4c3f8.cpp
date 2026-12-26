// REL unit .text 0x4C3F8..0x4C430: destroy the global object through its
// vtable's 0x5C slot.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" extern void* lbl_80233CF8;

extern "C" long long fn_1_4C3F8(void) {
    void* object = lbl_80233CF8;
    return ((long long (*)(void*))(*(void***)object)[0x5C / 4])(object);
}
