// REL unit .text 0xEDC8C..0xEDCC4: calls one helper, then a second one on
// self and self+0x3C.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct Obj {
    char pad0[0x3C];
};

extern "C" void fn_1_ED088(void* self);
extern "C" void fn_1_ED1D4(void* self, void* p);

extern "C" void fn_1_EDC8C(Obj* self) {
    fn_1_ED088(self);
    fn_1_ED1D4(self, (char*)self + 0x3C);
}
