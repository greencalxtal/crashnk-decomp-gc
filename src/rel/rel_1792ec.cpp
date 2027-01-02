// REL unit .text 0x1792EC..0x17934C (carved from auto/tu_1792ec).
//
// Releases the member at self+4 through the virtual slot at vtable +0x2C on
// the object at self+0 (the member is the argument), then clears five fields
// in the retail order 4, 0xC, 0x10, 0x14, 8.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "ig/ig_vtable_header.h"

typedef unsigned long u32;

struct Releasable {
    IG_MWCC_VT_HEADER();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void release(void* member);  // 0x2C
};

struct Reader {
    Releasable* field00;  // 0x00
    void* field04;        // 0x04
    u32 field08;          // 0x08
    u32 field0C;          // 0x0C
    u32 field10;          // 0x10
    u32 field14;          // 0x14
};

extern "C" void fn_1_1792EC(Reader* self) {
    void* member = self->field04;
    if (member != 0) {
        self->field00->release(member);
    }
    self->field04 = 0;
    self->field0C = 0;
    self->field10 = 0;
    self->field14 = 0;
    self->field08 = 0;
}
