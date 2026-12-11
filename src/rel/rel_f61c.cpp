// REL unit .text 0xF61C..0xF664: release helper (twin group fn_1_F61C).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "rel/twins.h"

extern "C" void fn_1_59550(void* self, int flags);

struct F61CObj {
    TwinAllocator* allocator;   // 0x00
};

extern "C" void fn_1_F61C(F61CObj* self) {
    fn_1_59550(self, -1);
    self->allocator->free(self);
}
