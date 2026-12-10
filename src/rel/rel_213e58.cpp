// REL unit .text 0x213E58..0x213E90: initialises self with 3, then calls the
// second method on self.
//
// Names are local placeholders: only call targets are verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef int s32;

extern "C" void fn_1_213FE0(void* self, s32 v);
extern "C" void fn_1_214004(void* self);

extern "C" void fn_1_213E58(void* self) {
    fn_1_213FE0(self, 3);
    fn_1_214004(self);
}
