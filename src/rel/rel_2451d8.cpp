// REL unit .text 0x2451D8..0x24524C: constructor of a large object. Runs the
// first base constructor, installs the class vtable at +0, runs the second
// base constructor, stores the argument at +0xF0, clears +0xF4 and +0xF8 and
// bumps the global instance counter. Near variant of fn_1_2449AC
// (ctor_two_bases), which clears only +0xF4.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "rel/twins.h"

struct TwinObj_2451D8 {
    void* vt;           // 0x00
    u8 pad[0xEC];       // 0x04
    u32 fF0;            // 0xF0
    u32 fF4;            // 0xF4
    u32 fF8;            // 0xF8
};

extern void* lbl_1_data_34BD4[];
extern u32 lbl_1_data_34BD0;
extern "C" void fn_1_241B54(TwinObj_2451D8*);
extern "C" void fn_1_2419F0(TwinObj_2451D8*);

extern "C" TwinObj_2451D8* fn_1_2451D8(TwinObj_2451D8* self, u32 arg) {
    fn_1_241B54(self);
    *(void**)self = lbl_1_data_34BD4;
    fn_1_2419F0(self);
    self->fF0 = arg;
    self->fF4 = 0;
    self->fF8 = 0;
    lbl_1_data_34BD0++;
    return self;
}
