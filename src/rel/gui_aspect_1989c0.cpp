// REL unit .text 0x1989C0..0x1989E8: registers the GUI aspect's meta object
// factory. Names are placeholders: only symbols and callees are verified from
// the retail code.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_80057158(void* factory);
extern "C" void vv3DGuiAspect_getMetaObject();

extern "C" void fn_1_1989C0() {
    fn_80057158((void*)vv3DGuiAspect_getMetaObject);
}
