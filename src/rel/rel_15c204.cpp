// REL unit .text 0x15C204..0x15C244: calls fn_1_15C244 on +0 and +8, stores
// the result at +8->+0x10 and returns 0x13 (the fn_1_14D720 shape with
// another constant and callee).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "rel/twins.h"

extern "C" void* fn_1_15C244(void* a, void* b);

extern "C" s32 fn_1_15C204(TwinStoreObj* self) {
    void* r = fn_1_15C244(self->f0, self->f8);
    self->f8->f10 = r;
    return 0x13;
}
