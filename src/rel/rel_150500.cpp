// REL unit .text 0x150500..0x150540: calls fn_1_150540 on +0 and +8, stores
// the result at +8->+0x10 and returns 7. 1 more copy
// (src/rel/twins/store_call_result_7.tpl).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "rel/twins.h"

extern "C" void* fn_1_150540(void* a, void* b);

extern "C" s32 fn_1_150500(TwinStoreObj* self) {
    void* r = fn_1_150540(self->f0, self->f8);
    self->f8->f10 = r;
    return 7;
}
