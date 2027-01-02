// REL unit .text 0x94B0..0x9550 (inside auto/tu_0094b0): run the destroy then
// the release virtual on every queued object and empty the queue.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "ig/ig_vtable_header.h"

struct Queued {
    IG_MWCC_VT_HEADER();
    virtual void v08();
    virtual void destroy();  // 0x0C
    virtual void release();  // 0x10
};

extern "C" void fn_1_94B0(char* self) {
    for (int i = 0; i < *(int*)(self + 0x40); i++) {
        Queued* object = ((Queued**)self)[i];
        object->destroy();
    }
    for (int i = 0; i < *(int*)(self + 0x40); i++) {
        Queued* object = ((Queued**)self)[i];
        object->release();
    }
    *(int*)(self + 0x40) = 0;
}
