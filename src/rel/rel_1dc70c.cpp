// REL unit .text 0x1DC70C..0x1DC7FC (VV rendering: object lookup and child teardown).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "rel/vv_particle.h"

// vtable slots by retail byte offset; dXX are fillers.
struct Factory {
    virtual void d08();
    virtual void d0C();
    virtual void d10();
    virtual void d14();
    virtual void d18();
    virtual void d1C();
    virtual void d20();
    virtual void d24();
    virtual void d28();
    virtual void d2C();
    virtual void d30();
    virtual void d34();
    virtual void d38();
    virtual void d3C();
    virtual void d40();
    virtual void d44();
    virtual void d48();
    virtual void d4C();
    virtual void d50();
    virtual void d54();
    virtual void d58();
    virtual void d5C();
    virtual void d60();
    virtual void d64();
    virtual void d68();
    virtual void d6C();
    virtual void d70();
    virtual void d74();
    virtual void d78();
    virtual void d7C();
    virtual void d80();
    virtual void d84();
    virtual void d88();
    virtual void d8C();
    virtual void d90();
    virtual void d94();
    virtual void d98();
    virtual void d9C();
    virtual void dA0();
    virtual void dA4();
    virtual void dA8();
    virtual void dAC();
    virtual void dB0();
    virtual void dB4();
    virtual void apply(void* arg);
};
// vtable slots by retail byte offset; dXX are fillers.
struct Parent {
    virtual void d08();
    virtual void d0C();
    virtual void d10();
    virtual void d14();
    virtual void d18();
    virtual void d1C();
    virtual void d20();
    virtual void d24();
    virtual void d28();
    virtual void d2C();
    virtual void d30();
    virtual void d34();
    virtual void d38();
    virtual void d3C();
    virtual void d40();
    virtual void d44();
    virtual void d48();
    virtual void d4C();
    virtual s32 childCount();
    virtual void* child(s32 i);
    u32 rc;
};

struct Game730 {
    u8 pad00[0x64];
    void* pool;    // 0x64
};

extern "C" {
extern Game730* lbl_1_bss_730;
Factory* fn_1_1DB4F0(void* pool);
void fn_8011318C(void* child, void* parent);

void* fn_1_1DC70C(void* arg) {
    Factory* obj = fn_1_1DB4F0(lbl_1_bss_730->pool);
    obj->apply(arg);
    return obj;
}

// Removes every child (slot 0x50: any left, slot 0x54: child at index), then
// releases the object.
s32 fn_1_1DC76C(Parent* self) {
    if (self != 0) {
        while (self->childCount() != 0) {
            fn_8011318C(self->child(0), self);
        }
        self->rc = self->rc - 1;
        if ((self->rc & 0x7FFFFF) == 0) fn_800590E4(self);
    }
    return 1;
}
}
