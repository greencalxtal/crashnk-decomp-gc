// REL unit .text 0xE0D0..0xE104: calls a method on self, then releases the
// object at +8.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct Obj {
    char pad0[8];
    void* f8;
};

extern "C" void fn_1_E104(void* self);
extern "C" void fn_1_EFFC(void* p);

extern "C" void fn_1_E0D0(Obj* self) {
    fn_1_E104(self);
    fn_1_EFFC(self->f8);
}
