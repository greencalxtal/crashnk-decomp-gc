// REL unit .text 0x85150..0x851A4 (inside auto/tu_085150): calls the
// vtable slot at +0x1C with 0x28; on a non-zero result forwards that
// result and self to fn_1_858A4 and returns its value.
//
// Retail argument trace: r3=self and r4=0x28 for the virtual call; the
// fallback call keeps the virtual result in r3 and puts self in r4
// (mr r4,r31 after mr. r0,r3), so fn_1_858A4 takes (result, self).
//
// Names are local placeholders: only offsets and call targets are
// verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "ig/ig_vtable_header.h"

struct VTable {
    void* slots[16];    // raw slots by byte offset / 4; 0x1C -> slots[7]
};

struct Obj {
    VTable* vtable;     // 0x00
};

extern "C" int fn_1_858A4(int result, void* self);

struct VObj {
    IG_MWCC_VT_HEADER();
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4();
    virtual int slot(int arg); // +0x1C
};

extern "C" int fn_1_85150(Obj* self) {
    int result = ((VObj*)self)->slot(0x28);
    if (result != 0) {
        result = fn_1_858A4(result, self);
    }
    return result;
}
