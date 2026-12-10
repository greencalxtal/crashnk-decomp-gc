// REL unit .text 0x25A330..0x25A358: calls fn_1_236F64 with this object, the
// pointer at +0x4 and 0x11.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#pragma force_active on

struct TwinObj4 {
    int f0;             // 0x00
    void* p;            // 0x04
};

extern "C" void fn_1_236F64(void* self, void* p, int n);

extern "C" void fn_1_25A330(TwinObj4* s) {
    fn_1_236F64(s, s->p, 0x11);
}
