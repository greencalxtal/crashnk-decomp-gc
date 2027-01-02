// REL unit .text 0x16CD58..0x16CDCC (inside auto/tu_16cacc): destroy every
// element of the array at +0x30 (count +0x34) through virtual slot 0x24 of the
// owner at +0xC, then clear the count.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "ig/ig_vtable_header.h"

// Seven dummies put destroy at vtable offset 0x24 (8 + 4 * 7).
struct DestroyView {
    IG_MWCC_VT_HEADER();
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual void destroy(int arg);
};

extern "C" {
void fn_1_16CD58(char* self);
}

void fn_1_16CD58(char* self) {
    unsigned int off;
    unsigned int i;
    i = 0;
    off = 0;
    while (i < *(unsigned int*)(self + 0x34)) {
        DestroyView* object = *(DestroyView**)(self + 0xC);
        int arg = *(int*)(*(char**)(self + 0x30) + off);
        object->destroy(arg);
        i++;
        off += 4;
    }
    *(int*)(self + 0x34) = 0;
}
