// REL unit .text 0x17B6F0..0x17B71C: virtual call without arguments at vtable
// slot 0x40. Near variant of fn_1_17ABEC (virt_call_54). 1 identical copy
// elsewhere in the REL.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "rel/twins.h"

extern "C" void fn_1_17B6F0(TwinVirt16* self) {
    self->v14();
}
