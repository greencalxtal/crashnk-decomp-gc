// REL unit .text 0xACF34..0xACF74: runs three functions on the pointer at +0.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#pragma force_active on

struct TwinObj0 {
    void* p;                // 0x00
};

extern "C" void fn_80167104(void* p);
extern "C" void fn_801668DC(void* p);
extern "C" void fn_80166DA8(void* p);

extern "C" void fn_1_ACF34(TwinObj0* s) {
    fn_80167104(s->p);
    fn_801668DC(s->p);
    fn_80166DA8(s->p);
}
