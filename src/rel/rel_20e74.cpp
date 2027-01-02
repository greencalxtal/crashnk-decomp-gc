// REL unit .text 0x20E74..0x20EB0 (carved from auto/tu_020dc4).
//
// Dispatches through vtable slot 0x10 of the object at lbl_1_bss_7178: the
// object's +4 word is the vtable and +4 is also the receiver; the argument
// is self->[0].
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "ig/ig_vtable_header.h"

extern "C" {
extern void* lbl_1_bss_7178;

// Slot 0x10 = 8 + 4*2: two dummies, then get.
struct V {
    IG_MWCC_VT_HEADER();
    virtual void d00();
    virtual void d01();
    virtual int get(void* a);
};

int fn_1_20E74(void* self) {
    V* obj = (V*)((char*)lbl_1_bss_7178 + 4);
    return obj->get(*(void**)self);
}
}
