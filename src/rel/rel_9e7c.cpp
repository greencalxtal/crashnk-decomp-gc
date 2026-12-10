// REL unit .text 0x9E7C..0x9EA8: forwards the object at +0xC, self and the
// object at +8 to a helper.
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
    void* fC;
};

extern "C" void fn_1_A85C(void* a, void* b, void* c);

extern "C" void fn_1_9E7C(Obj* self) {
    fn_1_A85C(self->fC, self, self->f8);
}
