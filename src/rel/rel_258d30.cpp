// REL unit .text 0x258D30..0x258D58: calls fn_1_236F64 on the object and its
// pointer at +4 with 0xB (the fn_1_258C94 shape with another count). Nothing
// references it, so the link needs force_active (config.yml).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct TwinObj4 {
    int f0;             // 0x00
    void* p;            // 0x04
};

extern "C" void fn_1_236F64(void* self, void* p, int n);

extern "C" void fn_1_258D30(TwinObj4* s) {
    fn_1_236F64(s, s->p, 0xB);
}
