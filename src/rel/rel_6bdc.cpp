// REL unit .text 0x6BDC..0x6C4C: releases the singleton stored in
// lbl_1_bss_48BE0 through its owned allocator (vtable slot 0x2C) and clears
// the pointer. 17 identical copies (src/rel/twins/singleton_release_2c.tpl).
//
// Names are local placeholders: only offsets, vtable slots and call targets
// are verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "rel/twins.h"

struct SingletonRelease {
    TwinAllocator* allocator;   // 0x00
};

extern "C" SingletonRelease* lbl_1_bss_48BE0;
extern "C" void fn_1_13B304(void* self, int flags);

extern "C" void fn_1_6BDC() {
    if (lbl_1_bss_48BE0 != 0) {
        TwinAllocator* allocator = lbl_1_bss_48BE0->allocator;
        fn_1_13B304(lbl_1_bss_48BE0, -1);
        allocator->free(lbl_1_bss_48BE0);
        lbl_1_bss_48BE0 = 0;
    }
}
