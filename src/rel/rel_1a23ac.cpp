// REL unit .text 0x1A23AC..0x1A23D0: returns the field at +0x44 of the global
// object, or 0 when the global is null (the fn_1_1A2A14 shape with another
// field).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct Global44 {
    char pad00[0x44];
    void* field44;      // 0x44
};

extern Global44* lbl_1_bss_4C070;

extern "C" void* fn_1_1A23AC() {
    Global44* g = lbl_1_bss_4C070;
    if (g != 0) {
        return g->field44;
    }
    return 0;
}
